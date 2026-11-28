// EAC probe monitor: arms the hypervisor's probe capture net and reports
// everything EAC asks in real time - CPUID leaves, VMX-detection MSR
// reads (FEATURE_CONTROL 0x3A, VMX caps 0x480-0x48B), PT writes - with
// attribution (EAC driver kernel RIP vs EAC usermode vs game).
//
// Drain: one PROBE_RECORD per vmcall - a 64-byte request/response
// single mapped page (audit FG02: no identity-map handoffs, no bulk
// root-context copies). Kernel drivers are enumerated with
// EnumDeviceDrivers (audit FG05: TH32CS_SNAPMODULE does NOT list
// kernel modules).
//
// Usage: eac-probe-monitor.exe
// Run BEFORE launching Rust. It waits for the EAC driver, arms the
// watch, then prints aggregated probes until killed.
#include <SharedCheatLibrary\communication.hpp>
#include <cpu.h>
#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#pragma comment(lib, "psapi.lib")

constexpr DWORD64 key = 0xcc717f65b6da49d2;

struct MODULE_RANGE { unsigned long long base, end; };

// G202: Windows 11 24H2 requires ENABLED SeDebugPrivilege for
// EnumDeviceDrivers to return valid image bases - an admin token alone
// is not enough (the call "succeeds" with a NULL-filled array)
static bool EnableDebugPrivilege() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(),
        TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token))
        return false;
    TOKEN_PRIVILEGES tp = {};
    tp.PrivilegeCount = 1;
    if (!LookupPrivilegeValueA(nullptr, "SeDebugPrivilege",
        &tp.Privileges[0].Luid)) {
        CloseHandle(token);
        return false;
    }
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    if (!AdjustTokenPrivileges(token, FALSE, &tp, sizeof(tp), nullptr, nullptr)) {
        CloseHandle(token);
        return false;
    }
    bool ok = GetLastError() != ERROR_NOT_ALL_ASSIGNED;
    CloseHandle(token);
    return ok;
}

// FG05: EnumDeviceDrivers is the API that actually enumerates loaded
// kernel modules (TH32CS_SNAPMODULE only sees the current user process)
static bool FindDriver(const char* wantName, MODULE_RANGE& out) {
    LPVOID drivers[1024];
    DWORD needed = 0;
    if (!EnumDeviceDrivers(drivers, sizeof(drivers), &needed))
        return false;
    DWORD count = needed / sizeof(LPVOID);
    if (count > 1024) count = 1024;
    // G202: detect the NULL-filled failure mode explicitly
    bool anyBase = false;
    for (DWORD i = 0; i < count; i++) {
        if (drivers[i]) { anyBase = true; break; }
    }
    if (!anyBase)
        return false;
    char name[64];
    for (DWORD i = 0; i < count; i++) {
        if (drivers[i] && GetDeviceDriverBaseNameA(drivers[i], name, sizeof(name))) {
            if (!_stricmp(name, wantName)) {
                out.base = (unsigned long long)drivers[i];
                // no size from this API: use a generous 4MB window -
                // attribution only needs the RIP inside the image
                out.end = out.base + 0x400000;
                return true;
            }
        }
    }
    return false;
}

static bool FindProcessModule(DWORD pid, const char* wantName, MODULE_RANGE& out) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
    if (snap == INVALID_HANDLE_VALUE) return false;
    MODULEENTRY32W me = { sizeof(me) };
    char name[64];
    if (!Module32FirstW(snap, &me)) { CloseHandle(snap); return false; }
    do {
        WideCharToMultiByte(CP_ACP, 0, me.szModule, -1, name, sizeof(name), 0, 0);
        if (!_stricmp(name, wantName)) {
            out.base = (unsigned long long)me.modBaseAddr;
            out.end = out.base + me.modBaseSize;
            CloseHandle(snap);
            return true;
        }
    } while (Module32NextW(snap, &me));
    CloseHandle(snap);
    return false;
}

static DWORD FindProcess(const char* wantName) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W pe = { sizeof(pe) };
    char name[64];
    if (!Process32FirstW(snap, &pe)) { CloseHandle(snap); return 0; }
    do {
        WideCharToMultiByte(CP_ACP, 0, pe.szExeFile, -1, name, sizeof(name), 0, 0);
        if (!_stricmp(name, wantName)) {
            DWORD pid = pe.th32ProcessID;
            CloseHandle(snap);
            return pid;
        }
    } while (Process32NextW(snap, &pe));
    CloseHandle(snap);
    return 0;
}

static const char* ReasonName(unsigned long long r) {
    switch (r & 0xffff) {
    case 10: return "CPUID";
    case 31: return "RDMSR";
    case 32: return "WRMSR";
    case 16: return "RDTSC";
    case 51: return "RDTSCP";
    default: return "OTHER";
    }
}

static const char* Attrib(const unsigned long long rec[5],
    MODULE_RANGE& drv, MODULE_RANGE& eacExe, MODULE_RANGE& game) {
    unsigned long long rip = rec[3];
    if (rip >= drv.base && rip < drv.end) return "EAC-DRIVER";
    if (rip >= eacExe.base && rip < eacExe.end) return "EAC-USER";
    if (rip >= game.base && rip < game.end) return "GAME";
    return "kernel";
}

// one record per vmcall: the kernel validates + copies into this page
static bool GetRecord(unsigned long long core, unsigned long long slot,
    unsigned long long rec[5], unsigned long long* cursor) {
    PROBE_RECORD* pReq = (PROBE_RECORD*)_aligned_malloc(sizeof(*pReq), 0x1000);
    if (!pReq) return false;
    memset(pReq, 0, sizeof(*pReq));
    pReq->core = core;
    pReq->slot = slot;
    NTSTATUS nt = CPU::CPUIDVmCall(VMCALL_GET_PROBE_RECORD, (ULONG64)pReq, 0, key);
    bool ok = (nt == 0);
    if (ok) {
        rec[0] = pReq->reason;
        rec[1] = pReq->leafOrMsr;
        rec[2] = pReq->guestCr3;
        rec[3] = pReq->rip;
        rec[4] = pReq->tsc;
        *cursor = pReq->cursor;
    }
    _aligned_free(pReq);
    return ok;
}

int main() {
    // redirected stdout (powershell *> capture) is FULLY buffered by
    // default: the startup lines sit in a 4KB stdio buffer and the log
    // reads as empty while the monitor is alive (the 2026-11-27 test's
    // blind probe log). Make it unbuffered like the ESP does.
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!CPU::IsHypervOn(key)) {
        printf("[-] hypervisor not running\n");
        return 1;
    }
    printf("[+] hypervisor running\n");

    // G202: the privilege EnumDeviceDrivers needs on 24H2
    if (!EnableDebugPrivilege()) {
        printf("[-] could not enable SeDebugPrivilege (run as admin)\n");
        return 1;
    }
    printf("[+] SeDebugPrivilege enabled\n");

    // core count probe: query core 0's cursor once (invalid slot would
    // be rejected; use slot 0 and just take the cursor)
    unsigned long long rec[5] = {}, cursor = 0;
    DWORD64 cores = 0;
    // discover the core count by probing until rejection
    for (DWORD64 c = 0; c < 64; c++) {
        if (!GetRecord(c, 0, rec, &cursor)) break;
        cores = c + 1;
    }
    printf("[+] cores visible: %llu\n", cores);
    if (!cores) { printf("[-] probe channel failed\n"); return 1; }

    // wait for the EAC driver (FG05: proper kernel module enumeration)
    MODULE_RANGE drv = {}, eacExe = {}, game = {};
    printf("[*] waiting for EasyAntiCheat_EOS.sys to load...\n");
    for (int wait = 0;; wait++) {
        if (FindDriver("EasyAntiCheat_EOS.sys", drv)) break;
        if ((wait % 15) == 0)   // 30s heartbeat: liveness in the log
            printf("[.] still waiting for the EAC driver (%ds)...\n", wait * 2);
        Sleep(2000);
    }
    printf("[+] EAC driver: 0x%llx-0x%llx\n", drv.base, drv.end);

    // FG05: refresh the process modules AFTER they appear (not sampled
    // once at startup)
    DWORD eacPid = 0, gamePid = 0;
    for (int i = 0; i < 150; i++) {
        if (!eacPid) eacPid = FindProcess("EasyAntiCheat_EOS.exe");
        if (!gamePid) gamePid = FindProcess("RustClient.exe");
        if (eacPid) FindProcessModule(eacPid, "EasyAntiCheat_EOS.exe", eacExe);
        if (gamePid) FindProcessModule(gamePid, "RustClient.exe", game);
        if (eacExe.base && game.base) break;
        Sleep(2000);
    }
    printf("    EAC exe:  0x%llx-0x%llx (pid %lu)\n", eacExe.base, eacExe.end, eacPid);
    printf("    game exe: 0x%llx-0x%llx (pid %lu)\n", game.base, game.end, gamePid);

    // arm the watch (single page, aligned). G201: the old test
    // `(0x1000 - (pw & 0xfff)) < sizeof` parsed as `(0x1000 - pw) & 0xfff`
    // - zero for every aligned pointer - and rejected ALL allocations
    PROBE_WATCH* pw = (PROBE_WATCH*)_aligned_malloc(sizeof(*pw), 0x1000);
    if (!pw || (((uintptr_t)pw & 0xfff) + sizeof(*pw) > 0x1000)) {
        printf("[-] watch buffer not page-contained\n");
        return 1;
    }
    memset(pw, 0, sizeof(*pw));
    pw->ranges[0][0] = drv.base;   pw->ranges[0][1] = drv.end;
    pw->ranges[1][0] = eacExe.base; pw->ranges[1][1] = eacExe.end;
    pw->ranges[2][0] = game.base;  pw->ranges[2][1] = game.end;
    pw->arm = 1;
    NTSTATUS nt = CPU::CPUIDVmCall(VMCALL_SET_PROBE_WATCH, (ULONG64)pw, 0, key);
    if (nt != 0) {
        printf("[-] watch arm failed (0x%llx)\n", (unsigned long long)nt);
        return 1;
    }
    printf("[+] watch armed\n");
    _aligned_free(pw);

    std::vector<unsigned long long> cursors(cores, 0);
    std::map<std::string, unsigned long long> histo;
    unsigned long long total = 0;

    printf("[*] capturing - Ctrl+C to stop\n\n");
    for (int iter = 0;; iter++) {
        Sleep(3000);

        for (DWORD64 c = 0; c < cores; c++) {
            // probe the cursor with a cheap record read
            unsigned long long r[5] = {}, cur = 0;
            if (!GetRecord(c, 0, r, &cur)) continue;
            unsigned long long since = cur - cursors[c];
            if (!since) continue;
            unsigned long long avail = since > PROBE_RING_ENTRIES ? PROBE_RING_ENTRIES : since;

            // G205: drain with NO silent drops - advance the cursor after
            // each ACCEPTED record (the position just past it), so a
            // mid-drain producer advance or an early break only defers
            // the remaining records to the next tick, never skips them.
            // A newer cursor mid-drain (cur2 > cur) just means more
            // entries exist - they drain next tick.
            for (unsigned long long k = avail; k >= 1; k--) {
                unsigned long long slot = (cur - k) & (PROBE_RING_ENTRIES - 1);
                unsigned long long rec2[5] = {}, cur2 = 0;
                if (!GetRecord(c, slot, rec2, &cur2))
                    break;
                if (!rec2[0]) {
                    // empty slot within our window: count it consumed
                    cursors[c] = cur - k + 1;
                    continue;
                }
                const char* who = Attrib(rec2, drv, eacExe, game);
                char line[128];
                if ((rec2[0] & 0xffff) == 10) {
                    sprintf_s(line, "%s CPUID leaf 0x%x sub 0x%x",
                        who, (unsigned)(rec2[1] & 0xffffffff), (unsigned)(rec2[1] >> 32));
                } else {
                    sprintf_s(line, "%s %s 0x%llx", who, ReasonName(rec2[0]), rec2[1]);
                }
                histo[line]++;
                total++;
                cursors[c] = cur - k + 1;
            }
            // no forced advance here (G205): if the drain broke early,
            // cursors[c] stays at the last ACCEPTED record and the next
            // tick resumes from exactly there; a completed drain ends
            // with cursors[c] == cur naturally
        }

        printf("\r[iter %d] probes captured: %llu   \n", iter, total);
        if (iter % 5 == 4 && !histo.empty()) {
            printf("---- aggregate ----\n");
            std::vector<std::pair<unsigned long long, std::string>> v;
            for (auto& h : histo) v.push_back({ h.second, h.first });
            for (size_t i = 0; i < v.size(); i++)
                for (size_t j = i + 1; j < v.size(); j++)
                    if (v[j].first > v[i].first) std::swap(v[i], v[j]);
            for (size_t i = 0; i < v.size() && i < 40; i++)
                printf("  %8llu  %s\n", v[i].first, v[i].second.c_str());
        }
    }
    return 0;
}
