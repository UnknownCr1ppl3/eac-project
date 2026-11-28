// devo-runner: maps the payload through the AmdTools64 backend and arms the
// trace scrub. Load order discipline:
//
//   1. runner (this)      - creates shared section, maps payload, arms scrub
//   2. launch Rust        - EAC starts; no backend driver loaded, image freed,
//                           scrubbed; only the pool-resident payload remains
//   3. ESP                - opens the section, triggers scan, reads batches
//
// Usage:
//   devo-runner --sys <AmdTools64.sys> --inf <donor.inf>
//               --payload <devo.sys> [--game rust_client.exe] [--poll 500]

#include <windows.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../mapper/AmdMap.h"
#include "../payload/shared_protocol.h"

static void log_line(const char* line, void*)
{
    printf("[map] %s\n", line);
    fflush(stdout);
}

static std::vector<uint8_t> read_file(const std::string& path)
{
    HANDLE h = CreateFileA(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return {};
    LARGE_INTEGER sz{};
    if (!GetFileSizeEx(h, &sz) || sz.QuadPart <= 0 || sz.QuadPart > 0x1000000)
    {
        CloseHandle(h);
        return {};
    }
    std::vector<uint8_t> out((size_t)sz.QuadPart);
    DWORD got = 0;
    if (!ReadFile(h, out.data(), (DWORD)out.size(), &got, nullptr) || got != out.size())
        out.clear();
    CloseHandle(h);
    return out;
}

int main(int argc, char** argv)
{
    std::string sysPath, infPath, payloadPath;
    std::wstring gameName = L"rust_client.exe";
    uint32_t pollUs = 500;

    for (int i = 1; i + 1 < argc || i < argc; i += 2)
    {
        if (!strcmp(argv[i], "--sys") && i + 1 < argc) sysPath = argv[i + 1];
        else if (!strcmp(argv[i], "--inf") && i + 1 < argc) infPath = argv[i + 1];
        else if (!strcmp(argv[i], "--payload") && i + 1 < argc) payloadPath = argv[i + 1];
        else if (!strcmp(argv[i], "--game") && i + 1 < argc)
        {
            gameName.clear();
            for (const char* p = argv[i + 1]; *p; p++) gameName.push_back((wchar_t)*p);
        }
        else if (!strcmp(argv[i], "--poll") && i + 1 < argc) pollUs = (uint32_t)atoi(argv[i + 1]);
        else if (i + 1 >= argc) { printf("unknown/dangling arg: %s\n", argv[i]); return 2; }
    }

    if (sysPath.empty() || infPath.empty() || payloadPath.empty())
    {
        printf("usage: devo-runner --sys <AmdTools64.sys> --inf <donor.inf> "
               "--payload <devo.sys> [--game rust_client.exe] [--poll 500]\n");
        return 2;
    }

    // ---- 1. shared section + config (before mapping) ----
    HANDLE mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr,
                                        PAGE_READWRITE, 0, DEVO_SECTION_SIZE,
                                        DEVO_SECTION_NAME_W);
    if (!mapping || mapping == INVALID_HANDLE_VALUE)
    {
        printf("[-] CreateFileMapping failed: %lu\n", GetLastError());
        return 1;
    }
    void* view = MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0, 0, DEVO_SECTION_SIZE);
    if (!view)
    {
        printf("[-] MapViewOfFile failed: %lu\n", GetLastError());
        return 1;
    }
    memset(view, 0, DEVO_SECTION_SIZE);

    DevoConfig* cfg = (DevoConfig*)((uint8_t*)view + DEVO_OFF_CONFIG);
    cfg->magic = DEVO_MAGIC_CONFIG;
    cfg->pollUs = pollUs;
    wcsncpy(cfg->gameImageName, gameName.c_str(),
            sizeof(cfg->gameImageName) / sizeof(wchar_t) - 1);
    cfg->runnerFlags = 0;

    // ---- 2. map the payload ----
    std::vector<uint8_t> image = read_file(payloadPath);
    if (image.empty())
    {
        printf("[-] cannot read payload: %s\n", payloadPath.c_str());
        return 1;
    }
    printf("[+] payload: %s (%zu bytes)\n", payloadPath.c_str(), image.size());

    dl::AmdMapConfig mcfg;
    mcfg.subjectImage = std::move(image);
    mcfg.backendSysPath = sysPath;
    mcfg.donorInfPath = infPath;
    mcfg.freeAfterEntry = true;    // payload self-persists before entry returns
    mcfg.log = log_line;
    mcfg.logCtx = nullptr;

    printf("[+] mapping via AmdTools64 backend...\n");
    dl::AmdMapResult res = dl::RunAmdMap(mcfg);

    printf("%s entered=%d status=0x%lX base=%llX freed=%d\n",
           res.mapped ? "[+] mapped" : "[-] FAILED",
           (int)res.entered, (unsigned long)res.entryStatus,
           (unsigned long long)res.imageBase, (int)res.freed);
    if (!res.error.empty()) printf("[-] error: %s\n", res.error.c_str());
    if (!res.entered) return 1;

    printf("[+] staged driver name: %s (scrub target)\n", res.stagedDriverName.c_str());
    printf("[+] service: %s\n", res.serviceName.c_str());

    // ---- 3. arm the scrub (backends are closed now) ----
    strncpy(cfg->scrubNames[0], res.stagedDriverName.c_str(),
            sizeof(cfg->scrubNames[0]) - 1);
    strncpy(cfg->scrubNames[1], res.serviceName.c_str(),
            sizeof(cfg->scrubNames[1]) - 1);   // service name without .sys
    cfg->runnerFlags = DEVO_RUNFL_SCRUB_NOW;

    DevoStatus* st = (DevoStatus*)((uint8_t*)view + DEVO_OFF_STATUS);
    printf("[+] waiting for payload handshake...\n");
    for (int i = 0; i < 50; i++)   // up to 5s
    {
        if (st->magic == DEVO_MAGIC_STATUS) break;
        Sleep(100);
    }
    if (st->magic == DEVO_MAGIC_STATUS)
    {
        printf("[+] payload live: build=%u poolBase=%llX scrub=%u\n",
               st->buildNumber, (unsigned long long)st->imagePoolBase,
               st->scrubState);
    }
    else
    {
        printf("[-] payload did not report (section magic missing)\n");
    }

    UnmapViewOfFile(view);
    CloseHandle(mapping);   // payload's kernel handle keeps the object + name alive
    printf("[+] done. Launch the game, then the ESP. Section: %ls\n",
           DEVO_SECTION_NAME_W);
    return 0;
}
