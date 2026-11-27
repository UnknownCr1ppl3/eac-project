// temp-spoofer: REVERSIBLE usermode HWID identity spoofer.
//
// TEMP semantics: the spoofed identity is active for the session and
// RESTARTING the machine automatically reverts to the real HWID - a
// boot-time restore task (ONSTART, SYSTEM) runs the revert early at
// boot, long before EAC launches with the game. `restore` does the
// same thing manually. After reverting, the backups and the boot task
// clean themselves up.
//
// Mechanism: every touched registry key is first saved with `reg save`
// (hive format: values, types, security - byte exact), then the identity
// values are randomized (stable per seed). `reg restore` puts every key
// back exactly. Nothing irreversible happens (no shadow-copy deletion,
// no log clearing - those cannot be "temp" by definition).
//
// Usage:
//   temp-spoofer.exe spoof [seed]   - backup + apply + arm the boot revert
//   temp-spoofer.exe restore        - byte-exact revert + cleanup
//   temp-spoofer.exe status         - backup state
//
// Surface: the registry identity values EAC fingerprints (from the
// umspoof surface list + the working-checklist research): MachineGuid,
// ProductId/DigitalProductId, hardware-profile GUIDs, NIC
// NetworkAddress, NVIDIA client UUIDs, TPM AIK hash/ODUID, disk
// controller identifiers, install timestamps.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <string>
#include <vector>
#include <shlwapi.h>

#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "shlwapi.lib")

// ---------------------------------------------------------------- spec

struct VALUE_SPEC {
    HKEY root;
    const wchar_t* path;
    const wchar_t* value;
    enum Kind {
        KIND_UNIQUE,        // REG_SZ: random GUID-shaped string
        KIND_BINARY,        // REG_BINARY: random bytes (length preserved)
        KIND_QWORD,         // REG_QWORD: plausible timestamp
    } kind;
};

static const VALUE_SPEC kValues[] = {
    // core machine identity
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Cryptography", L"MachineGuid", VALUE_SPEC::KIND_UNIQUE },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"ProductId", VALUE_SPEC::KIND_UNIQUE },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"DigitalProductId", VALUE_SPEC::KIND_BINARY },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"DigitalProductId4", VALUE_SPEC::KIND_BINARY },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"BuildGUID", VALUE_SPEC::KIND_UNIQUE },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"InstallDate", VALUE_SPEC::KIND_QWORD },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"InstallTime", VALUE_SPEC::KIND_QWORD },

    // hardware profile / system identity
    { HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\SystemInformation", L"ComputerHardwareId", VALUE_SPEC::KIND_UNIQUE },
    { HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\SystemInformation", L"ComputerHardwareProductId", VALUE_SPEC::KIND_UNIQUE },

    // SQM / telemetry identity
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\SQMClient", L"MachineId", VALUE_SPEC::KIND_UNIQUE },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\SQMClient", L"WinSqmFirstSessionStartTime", VALUE_SPEC::KIND_QWORD },

    // Windows Update identity
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate", L"AccountDomainSid", VALUE_SPEC::KIND_UNIQUE },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate", L"PingID", VALUE_SPEC::KIND_UNIQUE },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate", L"SusClientId", VALUE_SPEC::KIND_UNIQUE },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate", L"SusClientIDValidation", VALUE_SPEC::KIND_BINARY },

    // GPU client identity
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\NVIDIA Corporation\\Global", L"ClientUUID", VALUE_SPEC::KIND_UNIQUE },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\NVIDIA Corporation\\Global", L"PersistenceIdentifier", VALUE_SPEC::KIND_UNIQUE },
    { HKEY_LOCAL_MACHINE, L"SOFTWARE\\NVIDIA Corporation\\Global\\CoProcManager", L"ChipsetMatchID", VALUE_SPEC::KIND_UNIQUE },

    // TPM-related identity values
    { HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\TPM\\WMI", L"WindowsAIKHash", VALUE_SPEC::KIND_BINARY },
    { HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\TPM\\ODUID", L"RandomSeed", VALUE_SPEC::KIND_BINARY },

    // IPv6 DUID (DHCP unique identifier)
    { HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\Tcpip6\\Parameters", L"Dhcpv6DUID", VALUE_SPEC::KIND_BINARY },
};

static const wchar_t* kNicClassPath =
    L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}";

static const wchar_t* kDiskControllerPath =
    L"HARDWARE\\DESCRIPTION\\System\\MultifunctionAdapter\\0\\DiskController";

// ---------------------------------------------------------------- state

static wchar_t g_exeDir[MAX_PATH];
static std::wstring g_backupDir;
static const wchar_t* kRestoreTaskName = L"TempSpooferRestore";

// forward declarations (ordering: RegisterBootRestore's verification
// path and DoSpoof's rollback path reference these)
static void UnregisterBootRestore();
static int DoRestore();

static void InitPaths() {
    GetModuleFileNameW(nullptr, g_exeDir, MAX_PATH);
    PathRemoveFileSpecW(g_exeDir);
    g_backupDir = std::wstring(g_exeDir) + L"\\spoof-backup";
    CreateDirectoryW(g_backupDir.c_str(), nullptr);
}

// ---------------------------------------------------------------- random

static unsigned long g_state = 1;
static void SeedRng(unsigned long seed) { g_state = seed ? seed : (unsigned long)GetTickCount64(); }
static unsigned long RngNext() {
    // xorshift32 - deterministic per seed (not cryptography; identity
    // values just need shape-plausible randomness)
    g_state ^= g_state << 13;
    g_state ^= g_state >> 17;
    g_state ^= g_state << 5;
    return g_state;
}

static std::wstring RandomGuidString() {
    wchar_t hex[37];
    const wchar_t* digits = L"0123456789abcdef";
    for (int i = 0; i < 36; i++) hex[i] = digits[RngNext() & 0xf];
    hex[36] = 0;
    hex[8] = hex[13] = hex[18] = hex[23] = L'-';
    wchar_t out[40];
    swprintf_s(out, L"{%s}", hex);
    return out;
}

static std::vector<BYTE> RandomBytes(size_t n) {
    std::vector<BYTE> v(n);
    for (size_t i = 0; i < n; i++) v[i] = (BYTE)(RngNext() & 0xff);
    return v;
}

static ULONGLONG RandomTimestamp() {
    // seed-deterministic (NOT wall-clock): same seed = same identity,
    // including the install timestamps. Anchor: 2019-01-01 + up to ~6yr.
    ULONGLONG anchor = 1546300800ULL;
    return anchor + (ULONGLONG)(RngNext() % (3600ULL * 24 * 2200));
}

static std::wstring RandomMacString() {
    // locally-administered unicast MAC as the NetworkAddress hex string
    BYTE mac[6];
    mac[0] = 0x02;
    for (int i = 1; i < 6; i++) mac[i] = (BYTE)(RngNext() & 0xff);
    wchar_t out[13];
    swprintf_s(out, L"%02X%02X%02X%02X%02X%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return out;
}

// ---------------------------------------------------------------- keys

struct KEY_ENTRY {
    HKEY root;
    std::wstring path;
    std::wstring tag;
};

static std::vector<KEY_ENTRY> CollectKeys() {
    std::vector<KEY_ENTRY> keys;
    auto add = [&](HKEY root, const wchar_t* path) {
        std::wstring p(path);
        for (auto& k : keys)
            if (k.root == root && k.path == p) return;
        std::wstring tag = p;
        for (auto& c : tag) if (c == L'\\' || c == L'{' || c == L'}' || c == L'=' || c == L' ') c = L'_';
        keys.push_back({ root, p, tag });
    };
    for (const auto& v : kValues) add(v.root, v.path);
    for (int i = 0; i < 100; i++) {
        wchar_t inst[8];
        swprintf_s(inst, L"%04d", i);
        std::wstring p = std::wstring(kNicClassPath) + L"\\" + inst;
        HKEY k;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, p.c_str(), 0, KEY_READ, &k) == ERROR_SUCCESS) {
            RegCloseKey(k);
            add(HKEY_LOCAL_MACHINE, p.c_str());
        }
    }
    add(HKEY_LOCAL_MACHINE, kDiskControllerPath);
    return keys;
}

// ---------------------------------------------------------------- backup / restore

static bool SaveKeyTree(HKEY root, const wchar_t* path, const std::wstring& tag) {
    // `reg save` = hive-format snapshot of the key AND its subkeys
    // (values, types, security - byte exact). Restore = `reg restore`.
    std::wstring subkey;
    if (root == HKEY_CURRENT_USER) subkey = L"HKCU\\" + std::wstring(path);
    else subkey = L"HKLM\\" + std::wstring(path);

    std::wstring file = g_backupDir + L"\\" + tag + L".hiv";
    std::wstring cmd = L"reg.exe save \"" + subkey + L"\" \"" + file + L"\" /y";
    int rc = _wsystem(cmd.c_str());
    if (rc != 0) {
        HKEY k;
        if (RegOpenKeyExW(root, path, 0, KEY_READ, &k) == ERROR_SUCCESS) {
            RegCloseKey(k);
            wprintf(L"[-] reg save FAILED (%d): %s\n", rc, subkey.c_str());
            return false;
        }
        // the key did not exist: mark it (restore will skip)
        std::wstring marker = file + L".absent";
        CloseHandle(CreateFileW(marker.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr));
        return true;
    }
    wprintf(L"[+] saved: %s\n", subkey.c_str());
    return true;
}

static bool RestoreKeyTree(HKEY root, const wchar_t* path, const std::wstring& tag) {
    std::wstring subkey;
    if (root == HKEY_CURRENT_USER) subkey = L"HKCU\\" + std::wstring(path);
    else subkey = L"HKLM\\" + std::wstring(path);

    std::wstring file = g_backupDir + L"\\" + tag + L".hiv";
    std::wstring marker = file + L".absent";
    if (GetFileAttributesW(marker.c_str()) != INVALID_FILE_ATTRIBUTES)
        return true;   // was absent before: nothing to put back
    if (GetFileAttributesW(file.c_str()) == INVALID_FILE_ATTRIBUTES)
        return true;   // never saved: nothing to restore

    std::wstring cmd = L"reg.exe restore \"" + subkey + L"\" \"" + file + L"\"";
    int rc = _wsystem(cmd.c_str());
    if (rc != 0) {
        wprintf(L"[-] reg restore FAILED (%d): %s\n", rc, subkey.c_str());
        return false;
    }
    wprintf(L"[+] restored: %s\n", subkey.c_str());
    return true;
}

// the boot task: ONSTART, SYSTEM, HIGHEST - reverts the identity early
// at boot (long before EAC launches with the game). This is what makes
// the spoofer TEMP: a restart returns the machine to its real HWID.
// NOTE: the exe path contains no spaces, so the /TR argument needs NO
// embedded quoting (cmd + schtasks quote-stripping makes nested quotes
// unreliable - a broken task = the revert never runs = temp becomes
// perm silently). If the tool is ever moved to a path with spaces,
// switch to a wrapper .cmd file instead of nested quotes.
static bool RegisterBootRestore() {
    std::wstring exe = g_exeDir;
    exe += L"\\temp-spoofer.exe";
    std::wstring cmd = L"schtasks.exe /Create /TN " + std::wstring(kRestoreTaskName)
        + L" /TR \"" + exe + L" restore\" /SC ONSTART /RU SYSTEM /RL HIGHEST /F";
    int rc = _wsystem(cmd.c_str());
    if (rc != 0) { wprintf(L"[-] boot restore task registration FAILED (%d)\n", rc); return false; }

    // verify the task actually registered with the intended action
    std::wstring query = L"schtasks.exe /Query /TN " + std::wstring(kRestoreTaskName) + L" /V /FO LIST";
    FILE* pipe = _wpopen(query.c_str(), L"r");
    if (pipe) {
        wchar_t line[512];
        bool found = false;
        while (fgetws(line, 512, pipe)) {
            if (wcsstr(line, exe.c_str()) && wcsstr(line, L"restore")) found = true;
        }
        _pclose(pipe);
        if (!found) {
            wprintf(L"[-] boot task registered but the action is WRONG - aborting\n");
            UnregisterBootRestore();
            return false;
        }
    }
    wprintf(L"[+] boot restore task registered + verified (revert happens at next RESTART)\n");
    return true;
}

static void UnregisterBootRestore() {
    std::wstring cmd = L"schtasks.exe /Delete /TN " + std::wstring(kRestoreTaskName) + L" /F";
    _wsystem(cmd.c_str());
}

static void RemoveBackups() {
    std::wstring cmd = L"cmd.exe /c rmdir /s /q \"" + g_backupDir + L"\"";
    _wsystem(cmd.c_str());
}

// ---------------------------------------------------------------- apply

static bool ApplyValue(HKEY root, const wchar_t* path, const wchar_t* value, VALUE_SPEC::Kind kind) {
    HKEY k;
    if (RegOpenKeyExW(root, path, 0, KEY_SET_VALUE, &k) != ERROR_SUCCESS)
        return false;
    bool ok = false;
    if (kind == VALUE_SPEC::KIND_UNIQUE) {
        std::wstring s = RandomGuidString();
        ok = RegSetValueExW(k, value, 0, REG_SZ, (const BYTE*)s.c_str(), (DWORD)((s.size() + 1) * sizeof(wchar_t))) == ERROR_SUCCESS;
    }
    else if (kind == VALUE_SPEC::KIND_QWORD) {
        ULONGLONG t = RandomTimestamp();
        ok = RegSetValueExW(k, value, 0, REG_QWORD, (const BYTE*)&t, sizeof(t)) == ERROR_SUCCESS;
    }
    else {   // KIND_BINARY: preserve the current length when present
        DWORD type = 0, sz = 0;
        if (RegQueryValueExW(k, value, nullptr, &type, nullptr, &sz) == ERROR_SUCCESS && type == REG_BINARY && sz) {
            std::vector<BYTE> b = RandomBytes(sz);
            ok = RegSetValueExW(k, value, 0, REG_BINARY, b.data(), sz) == ERROR_SUCCESS;
        }
        else {
            std::vector<BYTE> b = RandomBytes(16);
            ok = RegSetValueExW(k, value, 0, REG_BINARY, b.data(), (DWORD)b.size()) == ERROR_SUCCESS;
        }
    }
    RegCloseKey(k);
    return ok;
}

static void SpoofDiskControllers() {
    HKEY k;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, kDiskControllerPath, 0, KEY_READ, &k) != ERROR_SUCCESS)
        return;
    wchar_t name[256];
    for (DWORD idx = 0; RegEnumKeyW(k, idx, name, 256) == ERROR_SUCCESS; idx++) {
        std::wstring sub = std::wstring(kDiskControllerPath) + L"\\" + name;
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
    wprintf(L"[*] temp spoofer: seed 0x%08lx\n", seed);

    // 1. save every touched key EXACTLY as it is now
    auto keys = CollectKeys();
    wprintf(L"[*] saving %zu key trees...\n", keys.size());
    for (auto& k : keys)
        if (!SaveKeyTree(k.root, k.path.c_str(), k.tag)) return 2;

    // 2. apply the identity values
    wprintf(L"[*] applying identity...\n");
    int applied = 0, skipped = 0;
    for (const auto& v : kValues) {
        if (ApplyValue(v.root, v.path, v.value, v.kind)) applied++;
        else skipped++;
    }
    // NIC instances: NetworkAddress (create-or-replace)
    for (int i = 0; i < 100; i++) {
        wchar_t inst[8];
        swprintf_s(inst, L"%04d", i);
        std::wstring p = std::wstring(kNicClassPath) + L"\\" + inst;
        HKEY k;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, p.c_str(), 0, KEY_SET_VALUE, &k) == ERROR_SUCCESS) {
            std::wstring mac = RandomMacString();
            RegSetValueExW(k, L"NetworkAddress", 0, REG_SZ,
                (const BYTE*)mac.c_str(), (DWORD)((mac.size() + 1) * sizeof(wchar_t)));
            applied++;
            RegCloseKey(k);
        }
    }
    SpoofDiskControllers();

    // 3. arm the auto-revert: the next RESTART restores the real
    // identity (boot task, SYSTEM, early at boot). That is what makes
    // this a TEMP spoofer - reboot = old HWID back, no manual step.
    // If the task cannot be armed, ROLL BACK the spoof immediately: a
    // spoof without a revert path is a perm spoof, which is not this.
    if (!RegisterBootRestore()) {
        wprintf(L"[-] could not arm the boot revert - rolling back the spoof\n");
        DoRestore();
        return 2;
    }

    wprintf(L"[+] spoof applied: %d values written, %d skipped (absent parents)\n", applied, skipped);
    wprintf(L"[+] TEMP: the next RESTART reverts to the real HWID automatically\n");
    wprintf(L"[+] manual revert (same thing, now): temp-spoofer.exe restore\n");
    return 0;
}

static int DoRestore() {
    wprintf(L"[*] restoring the saved key trees...\n");
    auto keys = CollectKeys();
    int failed = 0;
    for (auto& k : keys)
        if (!RestoreKeyTree(k.root, k.path.c_str(), k.tag)) failed++;
    if (failed) {
        // keep the backups: a partial revert must remain retryable
        wprintf(L"[-] %d key restores FAILED - backups KEPT, retry restore\n", failed);
        return 2;
    }

    // all restores succeeded - now apply the real MAC: NIC adapters read
    // NetworkAddress at adapter START, so the live adapter may still run
    // the spoofed MAC until it restarts. Bounce them (at boot this is
    // free; live, it costs a brief reconnect)
    _wsystem(L"powershell.exe -NoProfile -Command \"Get-NetAdapter -ErrorAction SilentlyContinue | Where-Object {$_.Status -ne 'Disconnected'} | Restart-NetAdapter -Confirm:$false -ErrorAction SilentlyContinue\"");

    // consumed: remove the backups and the boot task so the reverted
    // state is clean (a later spoof re-registers both)
    RemoveBackups();
    UnregisterBootRestore();
    wprintf(L"[+] machine restored to the pre-spoof state (adapters bounced, backups + boot task cleaned)\n");
    return 0;
}

static int DoStatus() {
    auto keys = CollectKeys();
    int saved = 0, absent = 0;
    for (auto& k : keys) {
        std::wstring file = g_backupDir + L"\\" + k.tag + L".hiv";
        std::wstring marker = file + L".absent";
        if (GetFileAttributesW(marker.c_str()) != INVALID_FILE_ATTRIBUTES) absent++;
        else if (GetFileAttributesW(file.c_str()) != INVALID_FILE_ATTRIBUTES) saved++;
    }
    wprintf(L"backup state: %d key trees saved, %d absent-marked, %zu tracked\n",
        saved, absent, keys.size());
    wprintf(L"backup dir: %s\n", g_backupDir.c_str());
    return 0;
}

int wmain(int argc, wchar_t** argv) {
    InitPaths();
    if (argc < 2) {
        wprintf(L"temp-spoofer: TEMP usermode HWID identity spoofer\n\n");
        wprintf(L"  temp-spoofer.exe spoof [seed]   backup + apply + arm the boot revert\n");
        wprintf(L"  temp-spoofer.exe restore        byte-exact revert + cleanup\n");
        wprintf(L"  temp-spoofer.exe status         backup state\n\n");
        wprintf(L"TEMP = the next RESTART automatically reverts to the real HWID.\n");
        return 0;
    }
    if (!_wcsicmp(argv[1], L"spoof")) {
        unsigned long seed = (argc > 2) ? wcstoul(argv[2], nullptr, 0) : (unsigned long)GetTickCount64();
        return DoSpoof(seed);
    }
    if (!_wcsicmp(argv[1], L"restore")) return DoRestore();
    if (!_wcsicmp(argv[1], L"status")) return DoStatus();
    wprintf(L"unknown command: %s\n", argv[1]);
    return 1;
}
