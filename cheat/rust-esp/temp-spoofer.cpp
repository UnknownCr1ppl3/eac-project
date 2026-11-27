// temp-spoofer: REVERSIBLE usermode HWID identity spoofer.
//
// TEMP semantics: the spoofed identity is active for the session and
// RESTARTING the machine automatically reverts to the real HWID - a
// boot-time restore task (ONSTART, SYSTEM) runs the revert early at
// boot, long before EAC launches with the game. `restore` does the same
// thing manually.
//
// ARCHITECTURE (Sol READINESS AUDIT, replaces the hive-save design):
// - PER-VALUE manifest, not hive restores: before any mutation, every
//   touched value's {existence, type, size, bytes} is recorded in a
//   checksummed session manifest. Restore rewrites/deletes exactly
//   those values via RegSetValueEx/RegDeleteValue - no subtree
//   replacement, so unrelated state written between save and restore
//   survives, and open-key/hot-handle failure modes do not exist.
// - The boot task is armed and verified BEFORE the first mutation
//   (TS01): a crash at any point leaves either a clean machine (pre-
//   arm) or a machine the boot task heals (post-arm). Restore is
//   idempotent for every phase.
// - The session directory is the lock (TS04): a new spoof is refused
//   while a recoverable session exists; restore consumes it exactly.
// - Licensing metadata (ProductId/DigitalProductId*) is NOT touched
//   (TS03): randomizing structured licensing blobs risks activation
//   integrity; omission is the safe surface.
// - HKLM\HARDWARE disk-controller writes are session-only volatile
//   writes (TS07): PnP rebuilds them at boot - never restored.
// - Restore verifies by RE-READING every value against the manifest,
//   then deletes the session + boot task, each verified (TS10). With
//   no session present, restore is a self-cleaning no-op that also
//   removes a stale task.
//
// Usage:
//   temp-spoofer.exe spoof <seed>   - manifest + arm revert + apply
//   temp-spoofer.exe restore        - verified revert + cleanup
//   temp-spoofer.exe status         - session state
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <shlwapi.h>

#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "shlwapi.lib")

// ---------------------------------------------------------------- spec

enum GenKind {
    GEN_GUID,       // {8-4-4-4-12} hex, brace-wrapped (real GUID fields)
    GEN_HEX32,      // 32 hex chars, no braces (WU client IDs)
    GEN_MAC,        // 12 hex chars, locally-administered (NetworkAddress)
    GEN_DWORD_UNIX, // REG_DWORD unix seconds
    GEN_QWORD_UNIX, // REG_QWORD unix seconds
    GEN_QWORD_FT,   // REG_QWORD FILETIME (100ns since 1601)
    GEN_BINARY,     // existing REG_BINARY preserved length, random bytes;
                    // ABSENT values are SKIPPED, never created (TS06)
};

struct VALUE_SPEC {
    HKEY root;
    const wchar_t* path;
    const wchar_t* value;
    GenKind gen;
};

static const VALUE_SPEC kValues[] = {
    // core machine identity (real GUID-shaped fields)
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Cryptography", L"MachineGuid", GEN_GUID },
    { HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\SystemInformation", L"ComputerHardwareId", GEN_GUID },
    { HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\SystemInformation", L"ComputerHardwareProductId", GEN_GUID },

    // build metadata
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"BuildGUID", GEN_GUID },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"InstallDate", GEN_DWORD_UNIX },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"InstallTime", GEN_QWORD_FT },

    // SQM / telemetry identity
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\SQMClient", L"MachineId", GEN_GUID },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\SQMClient", L"WinSqmFirstSessionStartTime", GEN_QWORD_FT },

    // Windows Update identity (hex client IDs, not GUIDs)
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate", L"PingID", GEN_HEX32 },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate", L"SusClientId", GEN_HEX32 },

    // GPU client identity
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\NVIDIA Corporation\\Global", L"ClientUUID", GEN_GUID },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\NVIDIA Corporation\\Global", L"PersistentIdentifier", GEN_GUID },

    // structured binaries: length-preserved when present, skipped when absent
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\NVIDIA Corporation\\Global\\CoProcManager", L"ChipsetMatchID", GEN_BINARY },
    { HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\TPM\\WMI", L"WindowsAIKHash", GEN_BINARY },
    { HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\TPM\\ODUID", L"RandomSeed", GEN_BINARY },
    { HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\Tcpip6\\Parameters", L"Dhcpv6DUID", GEN_BINARY },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate", L"SusClientIDValidation", GEN_BINARY },

    // NOTE (TS03, deliberately absent): ProductId, DigitalProductId,
    // DigitalProductId4 - licensing metadata. Randomizing them risks
    // activation integrity; the license state is identity EAC can read,
    // but corrupting it hurts the machine more than the coverage helps.
};

static const wchar_t* kNicClassPath =
    L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}";

// ---------------------------------------------------------------- state

static wchar_t g_exeDir[MAX_PATH];
static std::wstring g_sessionDir;
static const wchar_t* kRestoreTaskName = L"TempSpooferRestore";

static void InitPaths() {
    GetModuleFileNameW(nullptr, g_exeDir, MAX_PATH);
    PathRemoveFileSpecW(g_exeDir);
    g_sessionDir = std::wstring(g_exeDir) + L"\\spoof-session";
}

static void UnregisterBootRestore();
static int DoRestore();

// ---------------------------------------------------------------- rng

static unsigned long g_state = 1;
static void SeedRng(unsigned long seed) { g_state = seed; }
static unsigned long RngNext() {
    g_state ^= g_state << 13;
    g_state ^= g_state >> 17;
    g_state ^= g_state << 5;
    return g_state;
}

// ---------------------------------------------------------------- manifest

#pragma pack(push, 1)
struct MANIFEST_HEADER {
    unsigned int magic;          // 'SPP1'
    unsigned int recordCount;
    unsigned int check;          // additive checksum of records
    unsigned int strBytes;       // exact string-pool size in bytes
    unsigned int dataBytes;      // exact data-pool size in bytes
};
struct VALUE_RECORD {
    HKEY root;
    unsigned int pathOff;        // byte offset into the string pool
    unsigned int valueOff;
    unsigned int gen;            // GenKind (informational)
    int exists;                  // original existence
    unsigned int type;           // original REG_* type
    unsigned int size;           // original byte size
    unsigned int dataOff;        // byte offset into the data pool
};
#pragma pack(pop)

struct Session {
    std::vector<VALUE_RECORD> records;
    std::vector<wchar_t> strPool;
    std::vector<BYTE> dataPool;
    std::vector<std::wstring> touchedNics;   // NIC instance ids (0000-form)
};

static unsigned int PoolStr(Session& s, const wchar_t* str) {
    unsigned int off = (unsigned int)(s.strPool.size() * sizeof(wchar_t));
    while (*str) s.strPool.push_back(*str++);
    s.strPool.push_back(0);
    return off;
}

static unsigned int RecordChecksum(const std::vector<VALUE_RECORD>& records) {
    unsigned int check = 0;
    for (const auto& r : records) {
        check += (unsigned int)(((size_t)r.root & 0xFFFFFFFF)
            + r.pathOff + r.valueOff + (unsigned)r.gen + (unsigned)r.exists
            + r.type + r.size + r.dataOff);
    }
    return check;
}

// read the ORIGINAL value state into a record (no mutation)
static bool RecordValue(Session& s, HKEY root, const wchar_t* path, const wchar_t* value, GenKind gen) {
    VALUE_RECORD r = {};
    r.root = root;
    r.pathOff = PoolStr(s, path);
    r.valueOff = PoolStr(s, value);
    r.gen = (unsigned int)gen;

    HKEY k;
    if (RegOpenKeyExW(root, path, 0, KEY_READ, &k) != ERROR_SUCCESS) {
        r.exists = 0;   // the whole key is absent: the value is absent
        s.records.push_back(r);
        return true;
    }
    DWORD type = 0, size = 0;
    if (RegQueryValueExW(k, value, nullptr, &type, nullptr, &size) != ERROR_SUCCESS) {
        r.exists = 0;
        RegCloseKey(k);
        s.records.push_back(r);
        return true;
    }
    r.exists = 1;
    r.type = type;
    r.size = size;
    r.dataOff = (unsigned int)s.dataPool.size();
    s.dataPool.resize(s.dataPool.size() + size);
    if (size) {
        LONG q = RegQueryValueExW(k, value, nullptr, &type, s.dataPool.data() + r.dataOff, &size);
        if (q != ERROR_SUCCESS) {
            RegCloseKey(k);
            return false;
        }
    }
    RegCloseKey(k);
    s.records.push_back(r);
    return true;
}

static bool WriteManifest(const Session& s) {
    CreateDirectoryW(g_sessionDir.c_str(), nullptr);
    std::wstring file = g_sessionDir + L"\\manifest.bin";

    MANIFEST_HEADER h = {};
    h.magic = 0x31505053;
    h.recordCount = (unsigned int)s.records.size();
    h.check = RecordChecksum(s.records);
    h.strBytes = (unsigned int)(s.strPool.size() * sizeof(wchar_t));
    h.dataBytes = (unsigned int)s.dataPool.size();

    std::wstring tmp = file + L".tmp";
    HANDLE f = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    auto wr = [&](const void* p, DWORD n) -> bool {
        DWORD written = 0;
        return WriteFile(f, p, n, &written, nullptr) && written == n;
    };
    bool ok = wr(&h, sizeof(h))
        && wr(s.records.data(), (DWORD)(s.records.size() * sizeof(VALUE_RECORD)))
        && wr(s.strPool.data(), h.strBytes)
        && (h.dataBytes ? wr(s.dataPool.data(), h.dataBytes) : true);
    CloseHandle(f);
    if (!ok) { DeleteFileW(tmp.c_str()); return false; }

    // atomic publish (TS04: complete or absent, never torn)
    if (!MoveFileExW(tmp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING))
        return false;

    HANDLE nf = CreateFileW((g_sessionDir + L"\\nics.txt").c_str(),
        GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (nf != INVALID_HANDLE_VALUE) {
        for (auto& n : s.touchedNics) {
            std::wstring line = n + L"\r\n";
            DWORD written = 0;
            WriteFile(nf, line.c_str(), (DWORD)(line.size() * sizeof(wchar_t)), &written, nullptr);
        }
        CloseHandle(nf);
    }
    return true;
}

static bool ReadManifest(Session& s) {
    HANDLE f = CreateFileW((g_sessionDir + L"\\manifest.bin").c_str(),
        GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    auto rd = [&](void* p, DWORD n) -> bool {
        DWORD got = 0;
        return ReadFile(f, p, n, &got, nullptr) && got == n;
    };
    MANIFEST_HEADER h = {};
    bool ok = rd(&h, sizeof(h))
        && h.magic == 0x31505053
        && h.recordCount && h.recordCount < 100000;
    if (ok) {
        s.records.resize(h.recordCount);
        ok = rd(s.records.data(), (DWORD)(h.recordCount * sizeof(VALUE_RECORD)));
    }
    if (ok && h.strBytes) {
        s.strPool.resize(h.strBytes / 2);
        ok = rd(s.strPool.data(), h.strBytes);
    }
    if (ok && h.dataBytes) {
        s.dataPool.resize(h.dataBytes);
        ok = rd(s.dataPool.data(), h.dataBytes);
    }
    CloseHandle(f);
    if (!ok) return false;

    // integrity (TS04): checksum + offset sanity - corrupt = failure
    if (RecordChecksum(s.records) != h.check) return false;
    for (const auto& r : s.records) {
        if ((DWORD)r.pathOff + 2 > h.strBytes) return false;
        if ((DWORD)r.valueOff + 2 > h.strBytes) return false;
        if (r.exists && (DWORD)r.dataOff + r.size > h.dataBytes) return false;
    }

    HANDLE nf = CreateFileW((g_sessionDir + L"\\nics.txt").c_str(),
        GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (nf != INVALID_HANDLE_VALUE) {
        char buf[8192];
        DWORD got = 0;
        while (ReadFile(nf, buf, sizeof(buf), &got, nullptr) && got) {
            std::wstring w((wchar_t*)buf, got / 2);
            size_t start = 0;
            while (start < w.size()) {
                size_t end = w.find(L'\r', start);
                if (end == std::wstring::npos) end = w.size();
                if (end > start) s.touchedNics.push_back(w.substr(start, end - start));
                start = end + 2;
            }
        }
        CloseHandle(nf);
    }
    return true;
}

static void DeleteSession() {
    std::wstring cmd = L"cmd.exe /c rmdir /s /q \"" + g_sessionDir + L"\"";
    _wsystem(cmd.c_str());
}

// ---------------------------------------------------------------- boot task

static bool RegisterBootRestore() {
    std::wstring exe = g_exeDir;
    exe += L"\\temp-spoofer.exe";
    // no-space path: /TR needs no nested quoting (a broken task = the
    // revert never runs = temp silently becomes perm)
    std::wstring cmd = L"schtasks.exe /Create /TN " + std::wstring(kRestoreTaskName)
        + L" /TR \"" + exe + L" restore\" /SC ONSTART /RU SYSTEM /RL HIGHEST /F";
    if (_wsystem(cmd.c_str()) != 0) return false;

    // verify the task back (TS08: query failure is FAILURE, not a pass)
    std::wstring query = L"schtasks.exe /Query /TN " + std::wstring(kRestoreTaskName) + L" /V /FO LIST";
    FILE* pipe = _wpopen(query.c_str(), L"r");
    if (!pipe) return false;
    wchar_t line[512];
    bool found = false;
    int rc = 0;
    while (fgetws(line, 512, pipe)) {
        if (wcsstr(line, exe.c_str()) && wcsstr(line, L"restore")) found = true;
    }
    rc = _pclose(pipe);
    return rc == 0 && found;
}

static void UnregisterBootRestore() {
    std::wstring cmd = L"schtasks.exe /Delete /TN " + std::wstring(kRestoreTaskName) + L" /F";
    _wsystem(cmd.c_str());
}

static bool TaskExists() {
    std::wstring query = L"schtasks.exe /Query /TN " + std::wstring(kRestoreTaskName);
    return _wsystem(query.c_str()) == 0;
}

// ---------------------------------------------------------------- generators

static std::wstring RandomGuid() {
    wchar_t hex[37];
    const wchar_t* digits = L"0123456789abcdef";
    for (int i = 0; i < 36; i++) hex[i] = digits[RngNext() & 0xf];
    hex[36] = 0;
    hex[8] = hex[13] = hex[18] = hex[23] = L'-';
    wchar_t out[40];
    swprintf_s(out, L"{%s}", hex);
    return out;
}

static std::wstring RandomHex(int chars) {
    const wchar_t* digits = L"0123456789abcdef";
    std::wstring s;
    s.reserve(chars);
    for (int i = 0; i < chars; i++) s += digits[RngNext() & 0xf];
    return s;
}

static std::wstring RandomMac() {
    BYTE mac[6];
    mac[0] = 0x02;   // locally-administered unicast
    for (int i = 1; i < 6; i++) mac[i] = (BYTE)(RngNext() & 0xff);
    wchar_t out[13];
    swprintf_s(out, L"%02X%02X%02X%02X%02X%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return out;
}

static DWORD RandUnixDword() {
    return 1546300800u + (RngNext() % (3600u * 24 * 2200));
}

static ULONGLONG RandQwordUnix() {
    return 1546300800ULL + (RngNext() % (3600ULL * 24 * 2200));
}

static ULONGLONG RandFiletime() {
    return (RandQwordUnix() + 11644473600ULL) * 10000000ULL;
}

// ---------------------------------------------------------------- apply

static bool ApplyValue(HKEY root, const wchar_t* path, const wchar_t* value, GenKind gen) {
    HKEY k;
    if (RegOpenKeyExW(root, path, 0, KEY_SET_VALUE, &k) != ERROR_SUCCESS)
        return false;
    bool ok = false;
    switch (gen) {
    case GEN_GUID: {
        std::wstring s = RandomGuid();
        ok = RegSetValueExW(k, value, 0, REG_SZ, (const BYTE*)s.c_str(), (DWORD)((s.size() + 1) * sizeof(wchar_t))) == ERROR_SUCCESS;
        break;
    }
    case GEN_HEX32: {
        std::wstring s = RandomHex(32);
        ok = RegSetValueExW(k, value, 0, REG_SZ, (const BYTE*)s.c_str(), (DWORD)((s.size() + 1) * sizeof(wchar_t))) == ERROR_SUCCESS;
        break;
    }
    case GEN_MAC: {
        std::wstring s = RandomMac();
        ok = RegSetValueExW(k, value, 0, REG_SZ, (const BYTE*)s.c_str(), (DWORD)((s.size() + 1) * sizeof(wchar_t))) == ERROR_SUCCESS;
        break;
    }
    case GEN_DWORD_UNIX: {
        DWORD v = RandUnixDword();
        ok = RegSetValueExW(k, value, 0, REG_DWORD, (const BYTE*)&v, sizeof(v)) == ERROR_SUCCESS;
        break;
    }
    case GEN_QWORD_UNIX: {
        ULONGLONG v = RandQwordUnix();
        ok = RegSetValueExW(k, value, 0, REG_QWORD, (const BYTE*)&v, sizeof(v)) == ERROR_SUCCESS;
        break;
    }
    case GEN_QWORD_FT: {
        ULONGLONG v = RandFiletime();
        ok = RegSetValueExW(k, value, 0, REG_QWORD, (const BYTE*)&v, sizeof(v)) == ERROR_SUCCESS;
        break;
    }
    case GEN_BINARY: {
        // length-preserving ONLY when the original exists; the caller
        // skips absent values (TS06: never create structured defaults)
        DWORD type = 0, size = 0;
        if (RegQueryValueExW(k, value, nullptr, &type, nullptr, &size) == ERROR_SUCCESS
            && type == REG_BINARY && size) {
            std::vector<BYTE> b(size);
            for (DWORD i = 0; i < size; i++) b[i] = (BYTE)(RngNext() & 0xff);
            ok = RegSetValueExW(k, value, 0, REG_BINARY, b.data(), size) == ERROR_SUCCESS;
        }
        break;
    }
    }
    RegCloseKey(k);
    return ok;
}

static void SpoofDiskControllers() {
    // HKLM\HARDWARE is volatile (TS07): PnP rebuilds these at boot, so
    // this write is session-only by construction - no restore needed
    const wchar_t* path = L"HARDWARE\\DESCRIPTION\\System\\MultifunctionAdapter\\0\\DiskController";
    HKEY k;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, path, 0, KEY_READ, &k) != ERROR_SUCCESS)
        return;
    wchar_t name[256];
    for (DWORD idx = 0; RegEnumKeyW(k, idx, name, 256) == ERROR_SUCCESS; idx++) {
        std::wstring sub = std::wstring(path) + L"\\" + name;
        HKEY sk;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, sub.c_str(), 0, KEY_SET_VALUE, &sk) == ERROR_SUCCESS) {
            std::wstring ident = L"AMD-SC" + std::to_wstring(RngNext() % 0xFFFF)
                + L" " + std::to_wstring(RngNext() % 0xFFFF);
            RegSetValueExW(sk, L"Identifier", 0, REG_SZ,
                (const BYTE*)ident.c_str(), (DWORD)((ident.size() + 1) * sizeof(wchar_t)));
            RegCloseKey(sk);
        }
    }
    RegCloseKey(k);
}

// ---------------------------------------------------------------- commands

static int DoSpoof(unsigned long seed) {
    SeedRng(seed);

    // TS04: the session dir is the lock - refuse while recoverable
    if (GetFileAttributesW(g_sessionDir.c_str()) != INVALID_FILE_ATTRIBUTES) {
        wprintf(L"[-] an active spoof session exists - run restore first\n");
        return 2;
    }

    Session s;
    wprintf(L"[*] recording original values into the manifest...\n");

    // 1. record every value's ORIGINAL state (no mutation yet)
    for (const auto& v : kValues)
        if (!RecordValue(s, v.root, v.path, v.value, v.gen)) return 2;

    // NIC instances: record NetworkAddress state + remember which we touch
    for (int i = 0; i < 100; i++) {
        wchar_t inst[8];
        swprintf_s(inst, L"%04d", i);
        std::wstring p = std::wstring(kNicClassPath) + L"\\" + inst;
        HKEY k;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, p.c_str(), 0, KEY_READ, &k) == ERROR_SUCCESS) {
            RegCloseKey(k);
            if (RecordValue(s, HKEY_LOCAL_MACHINE, p.c_str(), L"NetworkAddress", GEN_MAC))
                s.touchedNics.push_back(inst);
        }
    }

    // 2. write the manifest ATOMICALLY
    if (!WriteManifest(s)) {
        wprintf(L"[-] manifest write failed - nothing mutated, aborting\n");
        DeleteSession();
        return 2;
    }

    // 3. ARM + VERIFY the boot revert BEFORE the first mutation (TS01):
    // a crash from here on leaves a machine the boot task heals
    if (!RegisterBootRestore()) {
        wprintf(L"[-] could not arm/verify the boot revert - aborting\n");
        wprintf(L"    (nothing was mutated; removing the session + task)\n");
        DeleteSession();
        UnregisterBootRestore();
        return 2;
    }

    // 4. apply
    wprintf(L"[*] applying identity (seed 0x%08lx)...\n", seed);
    int applied = 0, skipped = 0;
    for (const auto& v : kValues) {
        // TS06: absent GEN_BINARY values are SKIPPED, never created
        bool skip = false;
        if (v.gen == GEN_BINARY) {
            HKEY k;
            if (RegOpenKeyExW(v.root, v.path, 0, KEY_QUERY_VALUE, &k) == ERROR_SUCCESS) {
                skip = RegQueryValueExW(k, v.value, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS;
                RegCloseKey(k);
            }
            else skip = true;
        }
        if (skip) { skipped++; continue; }
        if (ApplyValue(v.root, v.path, v.value, v.gen)) applied++;
        else skipped++;
    }
    for (int i = 0; i < 100; i++) {
        wchar_t inst[8];
        swprintf_s(inst, L"%04d", i);
        std::wstring p = std::wstring(kNicClassPath) + L"\\" + inst;
        HKEY k;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, p.c_str(), 0, KEY_SET_VALUE, &k) == ERROR_SUCCESS) {
            std::wstring mac = RandomMac();
            RegSetValueExW(k, L"NetworkAddress", 0, REG_SZ,
                (const BYTE*)mac.c_str(), (DWORD)((mac.size() + 1) * sizeof(wchar_t)));
            applied++;
            RegCloseKey(k);
        }
    }
    SpoofDiskControllers();

    wprintf(L"[+] spoof applied: %d values written, %d skipped\n", applied, skipped);
    wprintf(L"[+] TEMP: the next RESTART reverts to the real HWID automatically\n");
    wprintf(L"[+] manual revert (same thing, now): temp-spoofer.exe restore\n");
    return 0;
}

static int DoRestore() {
    // TS10: no session = self-cleaning no-op (also removes a stale task)
    if (GetFileAttributesW(g_sessionDir.c_str()) == INVALID_FILE_ATTRIBUTES) {
        if (TaskExists()) {
            UnregisterBootRestore();
            wprintf(L"[+] no session; stale boot task removed\n");
        }
        return 0;
    }

    Session s;
    if (!ReadManifest(s)) {
        // TS04: corrupt/missing manifest = FAILURE (never silent success)
        wprintf(L"[-] session manifest unreadable/corrupt - NOT cleaned\n");
        wprintf(L"    the boot task stays armed; manual recovery: the recorded\n");
        wprintf(L"    values are in the licensing/telemetry surfaces noted in the\n");
        wprintf(L"    audit - or restore the manifest from backup\n");
        return 2;
    }

    wprintf(L"[*] restoring %zu values from the manifest...\n", s.records.size());
    int failed = 0;
    for (const auto& r : s.records) {
        HKEY k;
        const wchar_t* path = s.strPool.data() + (r.pathOff / 2);
        const wchar_t* value = s.strPool.data() + (r.valueOff / 2);
        if (RegOpenKeyExW(r.root, path, 0, KEY_SET_VALUE, &k) != ERROR_SUCCESS) {
            if (r.exists) failed++;
            continue;
        }
        LONG rc;
        if (!r.exists) {
            rc = RegDeleteValueW(k, value);   // the spoof created it - remove
            if (rc != ERROR_SUCCESS && rc != ERROR_FILE_NOT_FOUND) failed++;
        }
        else {
            rc = RegSetValueExW(k, value, 0, r.type, s.dataPool.data() + r.dataOff, r.size);
            if (rc != ERROR_SUCCESS) failed++;
        }
        RegCloseKey(k);
    }
    if (failed) {
        // TS05: keep the session + task armed for retry
        wprintf(L"[-] %d restores FAILED - session + boot task KEPT (retry: restore)\n", failed);
        return 2;
    }

    // verify by RE-READING every recorded value (TS10)
    int mismatched = 0;
    for (const auto& r : s.records) {
        HKEY k;
        const wchar_t* path = s.strPool.data() + (r.pathOff / 2);
        const wchar_t* value = s.strPool.data() + (r.valueOff / 2);
        if (RegOpenKeyExW(r.root, path, 0, KEY_QUERY_VALUE, &k) != ERROR_SUCCESS) {
            if (r.exists) mismatched++;
            continue;
        }
        DWORD type = 0, size = 0;
        LONG q = RegQueryValueExW(k, value, nullptr, &type, nullptr, &size);
        if (r.exists) {
            if (q != ERROR_SUCCESS || type != r.type || size != r.size) {
                mismatched++;
                RegCloseKey(k);
                continue;
            }
            if (r.size) {
                std::vector<BYTE> now(size);
                RegQueryValueExW(k, value, nullptr, &type, now.data(), &size);
                if (memcmp(now.data(), s.dataPool.data() + r.dataOff, r.size)) mismatched++;
            }
        }
        else {
            if (q == ERROR_SUCCESS) mismatched++;   // should be gone
        }
        RegCloseKey(k);
    }
    if (mismatched) {
        wprintf(L"[-] %d values did not verify after restore - session KEPT\n", mismatched);
        return 2;
    }
    wprintf(L"[+] all %zu values verified byte-exact\n", s.records.size());

    // TS09: bounce only UP adapters (disabled/disconnected stay down)
    _wsystem(L"powershell.exe -NoProfile -Command \"Get-NetAdapter -ErrorAction SilentlyContinue | Where-Object {$_.Status -eq 'Up'} | Restart-NetAdapter -Confirm:$false -ErrorAction SilentlyContinue\"");

    // cleanup ORDER (TS10): session first, then the task, each verified
    DeleteSession();
    if (GetFileAttributesW(g_sessionDir.c_str()) != INVALID_FILE_ATTRIBUTES) {
        wprintf(L"[-] session dir removal failed - manual delete needed\n");
        return 2;
    }
    UnregisterBootRestore();
    if (TaskExists()) {
        wprintf(L"[-] boot task removal failed - remove manually:\n");
        wprintf(L"    schtasks /Delete /TN %s /F\n", kRestoreTaskName);
        return 2;
    }
    wprintf(L"[+] machine restored + verified; session and boot task cleaned\n");
    return 0;
}

static int DoStatus() {
    bool session = GetFileAttributesW(g_sessionDir.c_str()) != INVALID_FILE_ATTRIBUTES;
    wprintf(L"session: %s\n", session ? L"ACTIVE (spoof applied)" : L"none");
    wprintf(L"boot task: %s\n", TaskExists() ? L"armed" : L"absent");
    wprintf(L"session dir: %s\n", g_sessionDir.c_str());
    return 0;
}

int wmain(int argc, wchar_t** argv) {
    InitPaths();
    if (argc < 2) {
        wprintf(L"temp-spoofer: TEMP usermode HWID identity spoofer\n\n");
        wprintf(L"  temp-spoofer.exe spoof <seed>   manifest + arm revert + apply\n");
        wprintf(L"  temp-spoofer.exe restore        verified revert + cleanup\n");
        wprintf(L"  temp-spoofer.exe status         session state\n\n");
        wprintf(L"TEMP = the next RESTART automatically reverts to the real HWID.\n");
        return 0;
    }
    if (!_wcsicmp(argv[1], L"spoof")) {
        unsigned long seed = (argc > 2) ? wcstoul(argv[2], nullptr, 0) : 0;
        if (seed == 0) { wprintf(L"[-] provide a nonzero seed (identity is seed-stable)\n"); return 1; }
        return DoSpoof(seed);
    }
    if (!_wcsicmp(argv[1], L"restore")) return DoRestore();
    if (!_wcsicmp(argv[1], L"status")) return DoStatus();
    wprintf(L"unknown command: %s\n", argv[1]);
    return 1;
}
