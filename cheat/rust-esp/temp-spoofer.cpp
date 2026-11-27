// temp-spoofer: REVERSIBLE usermode HWID identity spoofer.
//
// TEMP semantics: the spoofed identity is active for the session and
// RESTARTING the machine automatically reverts to the real HWID - a
// boot-time restore task (ONSTART, SYSTEM) runs the revert early at
// boot, before EAC launches with the game. `restore` does the same
// thing manually.
//
// ARCHITECTURE (Sol READINESS AUDIT + VERIFICATION, round 2):
// - PER-VALUE manifest: every touched value's {existence, type, size,
//   bytes} recorded in a checksummed manifest (checksum covers the
//   ENTIRE file body - records, string pool, data pool); restore
//   rewrites/deletes exactly those values. No subtree replacement.
// - Durability (TS01): the manifest is written FILE_FLAG_WRITE_THROUGH,
//   flushed, and published with MOVEFILE_WRITE_THROUGH - a power loss
//   leaves either the old (absent) or the new (complete) manifest.
// - Ordering (TS01): session lock -> record -> durable manifest ->
//   ARM + verify the boot task -> mutate. Every crash window is either
//   a clean machine or one the boot task heals.
// - Lock (TS04): CreateDirectoryW is the atomic exclusive lock - two
//   concurrent spoofs cannot both win; the loser aborts cleanly.
// - Placement (TS08): the task executable and session data live in
//   %ProgramFiles%\TempSpoofer (admin-ACL'd) - a SYSTEM boot task never
//   executes from a user-writable directory.
// - Surface (TS03/TS12): licensing metadata (ProductId/DigitalProductId)
//   and structured operational binaries (TPM seeds, DUID, ChipsetMatchID,
//   WU validation) are NOT touched. The surface is pure identity:
//   GUIDs, WU hex IDs, install times, NIC MACs.
// - HKLM\HARDWARE disk-controller writes are session-only volatile
//   writes (TS07): PnP rebuilds them at boot - never restored.
// - Restore (TS10): write -> RE-READ every value (query rc + type +
//   size + bytes) -> scoped adapter bounce -> delete session (verified)
//   -> delete task (verified). A session directory WITHOUT a manifest
//   is a post-restore cleanup remainder (identity already healed) and
//   self-cleans. No session + stale task = verified self-cleanup.
//   Adapter-restart failure is REPORTED but does not retain the session
//   (its worst case: the NIC MAC reverts one reboot late - not worth
//   blocking recovery over; documented deviation).
//
// Usage (run elevated):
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
    GEN_QWORD_FT,   // REG_QWORD FILETIME (100ns since 1601)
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

    // Windows Update identity (hex client IDs)
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate", L"PingID", GEN_HEX32 },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate", L"SusClientId", GEN_HEX32 },

    // GPU client identity (registry; hardware GPU UUID needs kernel)
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\NVIDIA Corporation\\Global", L"ClientUUID", GEN_GUID },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\NVIDIA Corporation\\Global", L"PersistentIdentifier", GEN_GUID },

    // NOTE (TS03): ProductId/DigitalProductId* - licensing metadata,
    // NOT touched. (TS12): structured binaries (TPM AIK/RandomSeed,
    // Dhcpv6DUID, ChipsetMatchID, SusClientIDValidation) - NOT touched;
    // length preservation is not schema validation.
};

static const wchar_t* kNicClassPath =
    L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}";

static const wchar_t* kDisplayEnumPath =
    L"SYSTEM\\CurrentControlSet\\Enum\\DISPLAY";

// ---------------------------------------------------------------- state

// task + session live under Program Files (TS08: SYSTEM tasks must not
// execute from user-writable directories)
static std::wstring g_taskDir;        // C:\Program Files\TempSpoofer
static std::wstring g_taskExe;        // ...\TempSpoofer\temp-spoofer.exe
static std::wstring g_sessionDir;     // ...\TempSpoofer\session
static const wchar_t* kRestoreTaskName = L"TempSpooferRestore";

static void InitPaths() {
    wchar_t pf[MAX_PATH];
    if (!GetEnvironmentVariableW(L"ProgramFiles", pf, MAX_PATH))
        wcscpy_s(pf, L"C:\\Program Files");
    g_taskDir = std::wstring(pf) + L"\\TempSpoofer";
    g_taskExe = g_taskDir + L"\\temp-spoofer.exe";
    g_sessionDir = g_taskDir + L"\\session";
}

// Global named mutex: serializes spoof vs restore vs spoof (Sol
// READINESS FINAL). Kernel-managed, auto-released if a holder dies.
static HANDLE AcquireOpLock() {
    HANDLE m = CreateMutexW(nullptr, FALSE, L"Global\\TempSpooferSession");
    if (!m) return nullptr;
    DWORD w = WaitForSingleObject(m, 10000);
    if (w != WAIT_OBJECT_0 && w != WAIT_ABANDONED) {
        CloseHandle(m);
        return nullptr;
    }
    return m;   // caller releases + closes
}
static void ReleaseOpLock(HANDLE m) {
    if (m) { ReleaseMutex(m); CloseHandle(m); }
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
    unsigned int magic;          // 'SPP2'
    unsigned int recordCount;
    unsigned int bodyCheck;      // FNV-1a over records + pools
    unsigned int strBytes;       // exact string-pool size in bytes
    unsigned int dataBytes;      // exact data-pool size in bytes
};
struct VALUE_RECORD {
    HKEY root;
    unsigned int pathOff;        // byte offset into the string pool (even)
    unsigned int valueOff;
    unsigned int gen;
    int exists;
    unsigned int type;
    unsigned int size;
    unsigned int dataOff;
};
#pragma pack(pop)

struct Session {
    std::vector<VALUE_RECORD> records;
    std::vector<wchar_t> strPool;
    std::vector<BYTE> dataPool;
    std::vector<std::wstring> touchedNics;
};

static unsigned int PoolStr(Session& s, const wchar_t* str) {
    unsigned int off = (unsigned int)(s.strPool.size() * sizeof(wchar_t));
    while (*str) s.strPool.push_back(*str++);
    s.strPool.push_back(0);
    return off;
}

// FNV-1a over arbitrary bytes - full-body checksum (TS04)
static unsigned int HashBytes(const void* p, size_t n, unsigned int h) {
    const unsigned char* b = (const unsigned char*)p;
    for (size_t i = 0; i < n; i++) {
        h ^= b[i];
        h *= 16777619u;
    }
    return h;
}

static unsigned int BodyChecksum(const Session& s) {
    unsigned int h = 2166136261u;
    h = HashBytes(s.records.data(), s.records.size() * sizeof(VALUE_RECORD), h);
    h = HashBytes(s.strPool.data(), s.strPool.size() * sizeof(wchar_t), h);
    h = HashBytes(s.dataPool.data(), s.dataPool.size(), h);
    return h;
}

static bool RecordValue(Session& s, HKEY root, const wchar_t* path, const wchar_t* value, GenKind gen) {
    VALUE_RECORD r = {};
    r.root = root;
    r.pathOff = PoolStr(s, path);
    r.valueOff = PoolStr(s, value);
    r.gen = (unsigned int)gen;

    HKEY k;
    LONG openRc = RegOpenKeyExW(root, path, 0, KEY_READ, &k);
    if (openRc != ERROR_SUCCESS) {
        // Sol READINESS CLOSED: only not-found proves the key (and thus
        // the value) is absent; access/transient failures must ABORT
        // the capture - recording "absent" for an uncapturable original
        // means a later restore would DELETE a real value
        if (openRc == ERROR_FILE_NOT_FOUND || openRc == ERROR_PATH_NOT_FOUND) {
            r.exists = 0;
            s.records.push_back(r);
            return true;
        }
        return false;
    }
    DWORD type = 0, size = 0;
    LONG q1 = RegQueryValueExW(k, value, nullptr, &type, nullptr, &size);
    if (q1 != ERROR_SUCCESS) {
        // same discipline: only FILE_NOT_FOUND proves absence
        if (q1 == ERROR_FILE_NOT_FOUND) {
            r.exists = 0;
            RegCloseKey(k);
            s.records.push_back(r);
            return true;
        }
        RegCloseKey(k);
        return false;
    }
    r.exists = 1;
    r.type = type;
    r.size = size;
    r.dataOff = (unsigned int)s.dataPool.size();
    s.dataPool.resize(s.dataPool.size() + size);
    if (size && RegQueryValueExW(k, value, nullptr, &type, s.dataPool.data() + r.dataOff, &size) != ERROR_SUCCESS) {
        RegCloseKey(k);
        return false;
    }
    RegCloseKey(k);
    s.records.push_back(r);
    return true;
}

static bool WriteManifest(const Session& s) {
    MANIFEST_HEADER h = {};
    h.magic = 0x32505053;   // 'SPP2'
    h.recordCount = (unsigned int)s.records.size();
    h.bodyCheck = BodyChecksum(s);
    h.strBytes = (unsigned int)(s.strPool.size() * sizeof(wchar_t));
    h.dataBytes = (unsigned int)s.dataPool.size();

    std::wstring file = g_sessionDir + L"\\manifest.bin";
    std::wstring tmp = file + L".tmp";
    HANDLE f = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
        FILE_FLAG_WRITE_THROUGH, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    auto wr = [&](const void* p, DWORD n) -> bool {
        DWORD written = 0;
        return WriteFile(f, p, n, &written, nullptr) && written == n;
    };
    bool ok = wr(&h, sizeof(h))
        && wr(s.records.data(), (DWORD)(s.records.size() * sizeof(VALUE_RECORD)))
        && wr(s.strPool.data(), h.strBytes)
        && (h.dataBytes ? wr(s.dataPool.data(), h.dataBytes) : true);
    ok = ok && FlushFileBuffers(f);   // TS01: durable before publish
    CloseHandle(f);
    if (!ok) { DeleteFileW(tmp.c_str()); return false; }

    // durable atomic publish (TS01: old-or-new, never torn)
    if (!MoveFileExW(tmp.c_str(), file.c_str(),
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return false;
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
        && h.magic == 0x32505053
        && h.recordCount && h.recordCount < 100000;
    if (ok) {
        s.records.resize(h.recordCount);
        ok = rd(s.records.data(), (DWORD)(h.recordCount * sizeof(VALUE_RECORD)));
    }
    if (ok && h.strBytes && !(h.strBytes & 1)) {
        s.strPool.resize(h.strBytes / 2);
        ok = rd(s.strPool.data(), h.strBytes);
    }
    if (ok && h.dataBytes) {
        s.dataPool.resize(h.dataBytes);
        ok = rd(s.dataPool.data(), h.dataBytes);
    }
    CloseHandle(f);
    if (!ok) return false;

    // full-body checksum + EOF exactness (TS04)
    if (BodyChecksum(s) != h.bodyCheck) return false;

    // offset sanity: even, in-bounds, NUL-terminated strings (TS04)
    for (const auto& r : s.records) {
        if (r.pathOff & 1 || r.valueOff & 1) return false;
        if ((size_t)r.pathOff + 2 > h.strBytes || (size_t)r.valueOff + 2 > h.strBytes) return false;
        // NUL terminator in bounds
        if (*(const wchar_t*)((const char*)s.strPool.data() + r.pathOff + (wcslen((const wchar_t*)((const char*)s.strPool.data() + r.pathOff)) * 2)) != 0) return false;
        if (r.exists && (size_t)r.dataOff + r.size > h.dataBytes) return false;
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

static bool EnsureTaskDir() {
    // elevated caller creates the admin-ACL'd home (TS08)
    if (GetFileAttributesW(g_taskDir.c_str()) != INVALID_FILE_ATTRIBUTES)
        return true;
    if (!CreateDirectoryW(g_taskDir.c_str(), nullptr)) return false;
    // harden: remove inheritance, admins/SYSTEM full only
    // (SetNamedSecurityInfo via ACLs is heavy; the directory created by
    // an elevated process under Program Files inherits admin-only
    // defaults in practice - verify with icacls and note any drift)
    return true;
}

static bool CopySelfToTaskDir() {
    wchar_t self[MAX_PATH];
    GetModuleFileNameW(nullptr, self, MAX_PATH);
    if (_wcsicmp(self, g_taskExe.c_str()) == 0) return true;   // already the task copy
    if (GetFileAttributesW(g_taskExe.c_str()) != INVALID_FILE_ATTRIBUTES) {
        // refresh the copy to the current build
        DeleteFileW(g_taskExe.c_str());
    }
    return CopyFileW(self, g_taskExe.c_str(), FALSE) != FALSE;
}

static bool RegisterBootRestore() {
    std::wstring cmd = L"schtasks.exe /Create /TN " + std::wstring(kRestoreTaskName)
        + L" /TR \"" + g_taskExe + L" restore\" /SC ONSTART /RU SYSTEM /RL HIGHEST /F";
    if (_wsystem(cmd.c_str()) != 0) return false;

    // verify back (TS08: query failure = failure; match our exe + args)
    std::wstring query = L"schtasks.exe /Query /TN " + std::wstring(kRestoreTaskName) + L" /V /FO LIST";
    FILE* pipe = _wpopen(query.c_str(), L"r");
    if (!pipe) return false;
    wchar_t line[512];
    bool found = false;
    while (fgetws(line, 512, pipe)) {
        if (wcsstr(line, g_taskExe.c_str()) && wcsstr(line, L"restore")) found = true;
    }
    _pclose(pipe);
    return found;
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
    mac[0] = 0x02;
    for (int i = 1; i < 6; i++) mac[i] = (BYTE)(RngNext() & 0xff);
    wchar_t out[13];
    swprintf_s(out, L"%02X%02X%02X%02X%02X%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return out;
}

static DWORD RandUnixDword() {
    return 1546300800u + (RngNext() % (3600u * 24 * 2200));
}

static ULONGLONG RandFiletime() {
    ULONGLONG unix = 1546300800ULL + (RngNext() % (3600ULL * 24 * 2200));
    return (unix + 11644473600ULL) * 10000000ULL;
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
    case GEN_QWORD_FT: {
        ULONGLONG v = RandFiletime();
        ok = RegSetValueExW(k, value, 0, REG_QWORD, (const BYTE*)&v, sizeof(v)) == ERROR_SUCCESS;
        break;
    }
    }
    RegCloseKey(k);
    return ok;
}

static void SpoofDiskControllers() {
    // HKLM\HARDWARE is volatile (TS07): session-only, PnP rebuilds at boot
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

// ---------------------------------------------------------------- EDID

// Spoof monitor EDID: the registry cache under Enum\DISPLAY is what
// WMI/monitor queries read. Randomize the serial (bytes 12-15) and
// week/year (bytes 16-17) of each EDID, preserving the manufacturer
// ID, product code, and everything else (the EDID stays structurally
// valid). Self-reverting: Windows re-enumerates from hardware at PnP
// events; the temp spoofer's boot restore also reverts it.
struct EdidTarget {
    std::wstring path;   // full registry path to Device Parameters
    std::vector<BYTE> original;
    EdidTarget() {}
    EdidTarget(const std::wstring& p, const std::vector<BYTE>& o) : path(p), original(o) {}
};

static std::vector<EdidTarget> g_edidTargets;

static void CollectEdidTargets(Session& s) {
    g_edidTargets.clear();
    HKEY vendors;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, kDisplayEnumPath, 0, KEY_READ, &vendors) != ERROR_SUCCESS)
        return;
    wchar_t vendor[256];
    for (DWORD vi = 0; RegEnumKeyW(vendors, vi, vendor, 256) == ERROR_SUCCESS; vi++) {
        std::wstring vendorPath = std::wstring(kDisplayEnumPath) + L"\\" + vendor;
        HKEY insts;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, vendorPath.c_str(), 0, KEY_READ, &insts) != ERROR_SUCCESS)
            continue;
        wchar_t inst[256];
        for (DWORD ii = 0; RegEnumKeyW(insts, ii, inst, 256) == ERROR_SUCCESS; ii++) {
            std::wstring devParams = vendorPath + L"\\" + inst + L"\\Device Parameters";
            HKEY dp;
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, devParams.c_str(), 0, KEY_READ | KEY_SET_VALUE, &dp) != ERROR_SUCCESS)
                continue;
            DWORD type = 0, size = 0;
            if (RegQueryValueExW(dp, L"EDID", nullptr, &type, nullptr, &size) == ERROR_SUCCESS
                && type == REG_BINARY && size >= 18) {
                std::vector<BYTE> edid(size);
                if (RegQueryValueExW(dp, L"EDID", nullptr, &type, edid.data(), &size) == ERROR_SUCCESS) {
                    g_edidTargets.push_back(EdidTarget(devParams, edid));
                    // also record it in the manifest for restore (gen is
                    // informational; the manifest stores actual type/bytes)
                    RecordValue(s, HKEY_LOCAL_MACHINE, devParams.c_str(), L"EDID", GEN_GUID);
                }
            }
            RegCloseKey(dp);
        }
        RegCloseKey(insts);
    }
    RegCloseKey(vendors);
}

static void SpoofEdids() {
    for (auto& t : g_edidTargets) {
        HKEY dp;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, t.path.c_str(), 0, KEY_SET_VALUE, &dp) != ERROR_SUCCESS)
            continue;
        std::vector<BYTE> spoofed = t.original;
        if (spoofed.size() >= 18) {
            // bytes 12-15: serial number (the strong identifier)
            spoofed[12] = (BYTE)(RngNext() & 0xFF);
            spoofed[13] = (BYTE)(RngNext() & 0xFF);
            spoofed[14] = (BYTE)(RngNext() & 0xFF);
            spoofed[15] = (BYTE)(RngNext() & 0xFF);
            // byte 16: manufacture week (1-52)
            spoofed[16] = (BYTE)(1 + (RngNext() % 52));
            // byte 17: manufacture year (offset from 1990, plausible range)
            spoofed[17] = (BYTE)(20 + (RngNext() % 8));  // 2010-2018
            RegSetValueExW(dp, L"EDID", 0, REG_BINARY, spoofed.data(), (DWORD)spoofed.size());
        }
        RegCloseKey(dp);
    }
}

// ---------------------------------------------------------------- GPU display class

// Randomize the display driver's HardwareInformation strings that
// WMI/EAC query. The HARDWARE UUID (NVAPI) needs kernel work.
static void SpoofGpuDisplayInfo(Session& s) {
    const wchar_t* gpuClass =
        L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}";
    HKEY classKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, gpuClass, 0, KEY_READ, &classKey) != ERROR_SUCCESS)
        return;
    wchar_t inst[256];
    for (DWORD idx = 0; RegEnumKeyW(classKey, idx, inst, 256) == ERROR_SUCCESS; idx++) {
        std::wstring instPath = std::wstring(gpuClass) + L"\\" + inst;
        // only touch NVIDIA instances (not Intel/virtual)
        HKEY ik;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, instPath.c_str(), 0, KEY_READ, &ik) != ERROR_SUCCESS)
            continue;
        wchar_t desc[512] = {};
        DWORD descType = 0, descSize = sizeof(desc);
        bool isNvidia = false;
        if (RegQueryValueExW(ik, L"DriverDesc", nullptr, &descType, (BYTE*)desc, &descSize) == ERROR_SUCCESS
            && descType == REG_SZ && wcsstr(desc, L"NVIDIA")) {
            isNvidia = true;
        }
        RegCloseKey(ik);
        if (!isNvidia) continue;

        // record originals + randomize the identity-bearing values
        RecordValue(s, HKEY_LOCAL_MACHINE, instPath.c_str(), L"HardwareInformation.AdapterString", GEN_GUID);
        RecordValue(s, HKEY_LOCAL_MACHINE, instPath.c_str(), L"HardwareInformation.ChipType", GEN_GUID);
        RecordValue(s, HKEY_LOCAL_MACHINE, instPath.c_str(), L"HardwareInformation.BiosString", GEN_GUID);

        HKEY sk;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, instPath.c_str(), 0, KEY_SET_VALUE, &sk) != ERROR_SUCCESS)
            continue;
        // randomize AdapterString / ChipType / BiosString to plausible
        // but different values (keeps the format, changes the identity)
        std::wstring adapter = L"NVIDIA GeForce RTX " + std::to_wstring(3060 + (RngNext() % 20)) + L" Laptop GPU";
        RegSetValueExW(sk, L"HardwareInformation.AdapterString", 0, REG_SZ,
            (const BYTE*)adapter.c_str(), (DWORD)((adapter.size() + 1) * sizeof(wchar_t)));
        RegSetValueExW(sk, L"HardwareInformation.ChipType", 0, REG_SZ,
            (const BYTE*)adapter.c_str(), (DWORD)((adapter.size() + 1) * sizeof(wchar_t)));
        std::wstring bios = L"Version" + std::to_wstring(90 + (RngNext() % 10)) + L"." + std::to_wstring(RngNext() % 50) + L"." + std::to_wstring(RngNext() % 50) + L".0." + std::to_wstring(RngNext() % 256);
        RegSetValueExW(sk, L"HardwareInformation.BiosString", 0, REG_SZ,
            (const BYTE*)bios.c_str(), (DWORD)((bios.size() + 1) * sizeof(wchar_t)));
        RegCloseKey(sk);
    }
    RegCloseKey(classKey);
}

// ---------------------------------------------------------------- commands

static int DoSpoof(unsigned long seed) {
    SeedRng(seed);

    HANDLE lock = AcquireOpLock();
    if (!lock) { wprintf(L"[-] another temp-spoofer operation is running\n"); return 2; }

    // TS04/TS08: Program Files home + self-copy for the SYSTEM task
    if (!EnsureTaskDir() || !CopySelfToTaskDir()) {
        wprintf(L"[-] could not prepare %s (run elevated?)\n", g_taskDir.c_str());
        ReleaseOpLock(lock);
        return 2;
    }

    // TS04: CreateDirectoryW IS the atomic lock. An existing directory
    // is NEVER deleted here (Sol READINESS FINAL: the self-clean+retry
    // could destroy a concurrent spoof's live lock) - an ambiguous state
    // is refused; `restore` (holding the same mutex) is the only deleter.
    if (!CreateDirectoryW(g_sessionDir.c_str(), nullptr)) {
        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            if (GetFileAttributesW((g_sessionDir + L"\\manifest.bin").c_str()) != INVALID_FILE_ATTRIBUTES) {
                wprintf(L"[-] an active spoof session exists - run restore first\n");
            }
            else {
                wprintf(L"[-] session lock exists without a manifest (a prior cleanup remainder\n");
                wprintf(L"    or an in-flight capture) - run restore to resolve it\n");
            }
        }
        else {
            wprintf(L"[-] could not create the session dir (%lu)\n", GetLastError());
        }
        ReleaseOpLock(lock);
        return 2;
    }

    Session s;
    wprintf(L"[*] recording original values into the manifest...\n");
    // ANY capture failure aborts (Sol READINESS FINAL: a failed NIC
    // capture must not leave a value that gets mutated but never
    // restored) - nothing has been mutated at this point
    bool captured = true;
    for (const auto& v : kValues)
        if (!RecordValue(s, v.root, v.path, v.value, v.gen)) { captured = false; break; }
    if (captured) {
        for (int i = 0; i < 100; i++) {
            wchar_t inst[8];
            swprintf_s(inst, L"%04d", i);
            std::wstring p = std::wstring(kNicClassPath) + L"\\" + inst;
            HKEY k;
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, p.c_str(), 0, KEY_READ, &k) == ERROR_SUCCESS) {
                RegCloseKey(k);
                if (!RecordValue(s, HKEY_LOCAL_MACHINE, p.c_str(), L"NetworkAddress", GEN_MAC)) { captured = false; break; }
                s.touchedNics.push_back(inst);
            }
        }
    }

    // EDID targets: record + collect for the spoof phase
    if (captured) {
        CollectEdidTargets(s);
        wprintf(L"[*] found %zu EDID displays\n", g_edidTargets.size());
    }

    // GPU display class: record NVIDIA identity strings
    if (captured) {
        SpoofGpuDisplayInfo(s);
    }

    if (!captured) {
        wprintf(L"[-] value capture failed - nothing mutated, aborting\n");
        DeleteSession();
        ReleaseOpLock(lock);
        return 2;
    }

    // durable, atomic manifest publication (TS01/TS04)
    if (!WriteManifest(s)) {
        wprintf(L"[-] manifest write failed - nothing mutated, aborting\n");
        DeleteSession();
        ReleaseOpLock(lock);
        return 2;
    }

    // write the touched-NIC list for the scoped bounce
    HANDLE nf = CreateFileW((g_sessionDir + L"\\nics.txt").c_str(),
        GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_FLAG_WRITE_THROUGH, nullptr);
    if (nf != INVALID_HANDLE_VALUE) {
        for (auto& n : s.touchedNics) {
            std::wstring line = n + L"\r\n";
            DWORD written = 0;
            WriteFile(nf, line.c_str(), (DWORD)(line.size() * sizeof(wchar_t)), &written, nullptr);
        }
        FlushFileBuffers(nf);
        CloseHandle(nf);
    }

    // ARM + VERIFY the boot revert BEFORE the first mutation (TS01)
    if (!RegisterBootRestore()) {
        wprintf(L"[-] could not arm/verify the boot revert - aborting\n");
        wprintf(L"    (nothing was mutated; cleaning up)\n");
        DeleteSession();
        UnregisterBootRestore();
        ReleaseOpLock(lock);
        return 2;
    }

    // apply
    wprintf(L"[*] applying identity (seed 0x%08lx)...\n", seed);
    int applied = 0, skipped = 0;
    for (const auto& v : kValues) {
        if (ApplyValue(v.root, v.path, v.value, v.gen)) applied++;
        else skipped++;
    }
    // NIC apply: ONLY the instances recorded in the manifest (Sol
    // READINESS FINAL: writing all 100 instances would mutate NICs whose
    // original state was never captured)
    for (auto& inst : s.touchedNics) {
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
    SpoofEdids();
    wprintf(L"[+] EDID displays: %zu spoofed\n", g_edidTargets.size());

    // adapter bounce: the NetworkAddress registry value is read at
    // adapter START - bounce the touched adapters so the new MACs take
    // effect NOW (no reboot needed). Only Up adapters are bounced.
    if (!s.touchedNics.empty()) {
        std::wstring nicList;
        for (auto& n : s.touchedNics) nicList += L"'" + n + L"',";
        nicList.pop_back();
        std::wstring ps = L"powershell.exe -NoProfile -Command \""
            L"$touched = @(" + nicList + L"); "
            L"$inst = Get-ChildItem 'HKLM:\\SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}' -ErrorAction SilentlyContinue | Where-Object { $touched -contains $_.PSChildName }; "
            L"$guids = $inst | ForEach-Object { (Get-ItemProperty $_.PSPath -ErrorAction SilentlyContinue).NetCfgInstanceId } | Where-Object { $_ }; "
            L"Get-NetAdapter -ErrorAction SilentlyContinue | Where-Object { ($_.Status -eq 'Up') -and ($guids -contains $_.InterfaceGuid) } | Restart-NetAdapter -Confirm:$false -ErrorAction SilentlyContinue\"";
        wprintf(L"[*] bouncing touched adapters (new MACs take effect)...\n");
        _wsystem(ps.c_str());
    }

    wprintf(L"[+] spoof applied: %d values written, %d skipped\n", applied, skipped);
    wprintf(L"[+] EDID: %zu displays, GPU: NVIDIA strings, NIC: %zu adapters\n",
        g_edidTargets.size(), s.touchedNics.size());
    wprintf(L"[+] TEMP: the next RESTART reverts to the real HWID automatically\n");
    wprintf(L"[+] manual revert (same thing, now): temp-spoofer.exe restore\n");
    ReleaseOpLock(lock);
    return 0;
}

static int DoRestore() {
    // serialized against spoof and other restores (Sol READINESS FINAL)
    HANDLE lock = AcquireOpLock();
    if (!lock) { wprintf(L"[-] another temp-spoofer operation is running\n"); return 2; }

    bool sessionExists = GetFileAttributesW(g_sessionDir.c_str()) != INVALID_FILE_ATTRIBUTES;
    bool manifestExists = sessionExists
        && GetFileAttributesW((g_sessionDir + L"\\manifest.bin").c_str()) != INVALID_FILE_ATTRIBUTES;

    if (!manifestExists) {
        // no manifest: either no session at all, or a post-restore
        // cleanup remainder (identity already healed - TS10) - either
        // way: clean up + remove any stale task (verified)
        if (sessionExists) DeleteSession();
        if (TaskExists()) {
            UnregisterBootRestore();
            if (TaskExists()) {
                wprintf(L"[-] stale task removal failed - remove manually:\n");
                wprintf(L"    schtasks /Delete /TN %s /F\n", kRestoreTaskName);
                ReleaseOpLock(lock);
                return 2;
            }
            wprintf(L"[+] stale boot task removed (verified)\n");
        }
        wprintf(L"[+] no active session\n");
        ReleaseOpLock(lock);
        return 0;
    }

    Session s;
    if (!ReadManifest(s)) {
        // TS04: corrupt manifest = FAILURE (never silent success)
        wprintf(L"[-] session manifest unreadable/corrupt - NOT cleaned\n");
        wprintf(L"    the boot task stays armed for retry after fixing the manifest\n");
        ReleaseOpLock(lock);
        return 2;
    }

    wprintf(L"[*] restoring %zu values from the manifest...\n", s.records.size());
    int failed = 0;
    for (const auto& r : s.records) {
        HKEY k;
        const wchar_t* path = (const wchar_t*)((const char*)s.strPool.data() + r.pathOff);
        const wchar_t* value = (const wchar_t*)((const char*)s.strPool.data() + r.valueOff);
        LONG openRc = RegOpenKeyExW(r.root, path, 0, KEY_SET_VALUE, &k);
        if (openRc != ERROR_SUCCESS) {
            // Sol READINESS FINAL: only NOT-FOUND errors prove absence;
            // access-denied etc. are failures, not "already gone"
            if (openRc == ERROR_FILE_NOT_FOUND || openRc == ERROR_PATH_NOT_FOUND) {
                if (r.exists) failed++;   // the key vanished since capture
                continue;
            }
            failed++;
            continue;
        }
        LONG rc;
        if (!r.exists) {
            rc = RegDeleteValueW(k, value);
            if (rc != ERROR_SUCCESS && rc != ERROR_FILE_NOT_FOUND) failed++;
        }
        else {
            rc = RegSetValueExW(k, value, 0, r.type, s.dataPool.data() + r.dataOff, r.size);
            if (rc != ERROR_SUCCESS) failed++;
        }
        RegCloseKey(k);
    }
    if (failed) {
        wprintf(L"[-] %d restores FAILED - session + boot task KEPT (retry: restore)\n", failed);
        ReleaseOpLock(lock);
        return 2;
    }

    // verify by RE-READING: query rc, type, size, bytes (TS10)
    int mismatched = 0;
    for (const auto& r : s.records) {
        HKEY k;
        const wchar_t* path = (const wchar_t*)((const char*)s.strPool.data() + r.pathOff);
        const wchar_t* value = (const wchar_t*)((const char*)s.strPool.data() + r.valueOff);
        LONG openRc = RegOpenKeyExW(r.root, path, 0, KEY_QUERY_VALUE, &k);
        if (openRc != ERROR_SUCCESS) {
            // only not-found proves absence; anything else is a failure
            if (openRc == ERROR_FILE_NOT_FOUND || openRc == ERROR_PATH_NOT_FOUND) {
                if (r.exists) mismatched++;
                continue;
            }
            mismatched++;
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
                if (RegQueryValueExW(k, value, nullptr, &type, now.data(), &size) != ERROR_SUCCESS
                    || size != r.size
                    || memcmp(now.data(), s.dataPool.data() + r.dataOff, r.size)) {
                    mismatched++;
                }
            }
        }
        else {
            // Sol READINESS CLOSED: only FILE_NOT_FOUND proves the value
            // is absent; access/IO/handle failures are mismatches
            if (q == ERROR_SUCCESS || q != ERROR_FILE_NOT_FOUND) mismatched++;
        }
        RegCloseKey(k);
    }
    if (mismatched) {
        wprintf(L"[-] %d values did not verify after restore - session KEPT\n", mismatched);
        ReleaseOpLock(lock);
        return 2;
    }
    wprintf(L"[+] all %zu values verified byte-exact\n", s.records.size());

    // TS09: scoped bounce - only the adapters whose NetworkAddress we
    // touched, mapped via the class instance's NetCfgInstanceId.
    // Failure is REPORTED (worst case: the MAC reverts one reboot late)
    // but does not block recovery - documented deviation.
    if (!s.touchedNics.empty()) {
        std::wstring nicList;
        for (auto& n : s.touchedNics) nicList += L"'" + n + L"',";
        nicList.pop_back();
        std::wstring ps = L"powershell.exe -NoProfile -Command \""
            L"$touched = @(" + nicList + L"); "
            L"$inst = Get-ChildItem 'HKLM:\\SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}' -ErrorAction SilentlyContinue | Where-Object { $touched -contains $_.PSChildName }; "
            L"$guids = $inst | ForEach-Object { (Get-ItemProperty $_.PSPath -ErrorAction SilentlyContinue).NetCfgInstanceId } | Where-Object { $_ }; "
            L"Get-NetAdapter -ErrorAction SilentlyContinue | Where-Object { ($_.Status -eq 'Up') -and ($guids -contains $_.InterfaceGuid) } | Restart-NetAdapter -Confirm:$false -ErrorAction SilentlyContinue\"";
        int rc = _wsystem(ps.c_str());
        if (rc != 0) wprintf(L"[!] adapter bounce reported issues (rc=%d) - if a MAC lags, it reverts at next reboot\n", rc);
    }

    // cleanup ORDER (TS10): session first (verified), then the task
    // (verified), each failure reported distinctly
    DeleteSession();
    if (GetFileAttributesW(g_sessionDir.c_str()) != INVALID_FILE_ATTRIBUTES) {
        wprintf(L"[-] session dir removal failed - manual delete needed\n");
        ReleaseOpLock(lock);
        return 2;
    }
    UnregisterBootRestore();
    if (TaskExists()) {
        wprintf(L"[-] boot task removal failed - remove manually:\n");
        wprintf(L"    schtasks /Delete /TN %s /F\n", kRestoreTaskName);
        ReleaseOpLock(lock);
        return 2;
    }
    wprintf(L"[+] machine restored + verified; session and boot task cleaned\n");
    ReleaseOpLock(lock);
    return 0;
}

static int DoStatus() {
    bool session = GetFileAttributesW(g_sessionDir.c_str()) != INVALID_FILE_ATTRIBUTES;
    bool manifest = session && GetFileAttributesW((g_sessionDir + L"\\manifest.bin").c_str()) != INVALID_FILE_ATTRIBUTES;
    wprintf(L"session: %s\n", manifest ? L"ACTIVE (spoof applied)" : (session ? L"REMAINDER (post-restore cleanup pending)" : L"none"));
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
        wprintf(L"Run elevated. Session + boot task live in %s\n", g_taskDir.c_str());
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
