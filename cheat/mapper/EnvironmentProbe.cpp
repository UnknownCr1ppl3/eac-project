#include "EnvironmentProbe.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>

namespace dl
{
    // Minimal NT surface resolved from ntdll at runtime; avoids linking the
    // lib against winternl.h semantics that drift between SDK versions.
    namespace
    {
        using NtQuerySystemInformationFn = long(__stdcall*)(void*, void*, uint32_t, uint32_t*);

        NtQuerySystemInformationFn GetNtQuery()
        {
            HMODULE h = GetModuleHandleA("ntdll.dll");
            if (!h)
                return nullptr;
            return reinterpret_cast<NtQuerySystemInformationFn>(
                reinterpret_cast<void*>(GetProcAddress(h, "NtQuerySystemInformation")));
        }

        bool ContainsLower(const std::string& hay, const std::string& needle)
        {
            return hay.find(needle) != std::string::npos;
        }

        // status/error formatting for failure diagnostics.
        std::string Hex32(uint32_t v)
        {
            char buf[12];
            std::snprintf(buf, sizeof(buf), "0x%08X", unsigned(v));
            return buf;
        }

        std::string ToLower(std::string s)
        {
            for (char& c : s)
                c = static_cast<char>(::tolower(static_cast<unsigned char>(c)));
            return s;
        }
    } // namespace

    bool EnvironmentProbe::QueryIntegrity(IntegrityState& out)
    {
        auto q = GetNtQuery();
        if (!q)
            return false;

        // SYSTEM_CODEINTEGRITY_INFORMATION { ULONG Length; ULONG Options; }
        uint32_t sci[2] = { 8, 0 };
        uint32_t returned = 0;
        long st = q(reinterpret_cast<void*>(103), sci, sizeof(sci), &returned);
        if (st != 0)
            return false;

        out.options = sci[1];
        // Bit positions per PHNT SYSTEM_CODEINTEGRITY_INFORMATION (see header).
        out.vbsEnabled   = (out.options & 0x0200u) != 0;
        out.ciEnabled    = (out.options & 0x0001u) != 0;
        out.testsign     = (out.options & 0x0002u) != 0;
        out.umci         = (out.options & 0x0004u) != 0;
        out.debugmode    = (out.options & 0x0080u) != 0;
        out.hvciKmci     = (out.options & 0x0400u) != 0;
        out.hvciAudit    = (out.options & 0x0800u) != 0;
        out.hvciStrict   = (out.options & 0x1000u) != 0;
        out.hvciIum      = (out.options & 0x2000u) != 0;
        out.whqlEnforced = (out.options & 0x4000u) != 0;
        return true;
    }

    bool EnvironmentProbe::QueryModules(std::vector<ModuleInfo>& out)
    {
        out.clear();
        auto q = GetNtQuery();
        if (!q)
            return false;

        // RTL_PROCESS_MODULE_INFORMATION (x64, stable since Vista):
        //   HANDLE Section;                     +0x00
        //   PVOID  MappedBase;                  +0x08
        //   PVOID  ImageBase;                   +0x10
        //   ULONG  ImageSize;                   +0x18
        //   ULONG  Flags;                       +0x1C
        //   USHORT LoadOrderIndex;              +0x20
        //   USHORT InitOrderIndex;              +0x22
        //   USHORT LoadCount;                   +0x24
        //   USHORT OffsetToFileName;            +0x26
        //   UCHAR  FullPathName[256];           +0x28
        // stride 0x128 per entry; table = { ULONG Count; entries[] }.
        constexpr uint32_t kModuleStride = 0x128;
        constexpr uint32_t kOffBase      = 0x10;
        constexpr uint32_t kOffSize      = 0x18;
        constexpr uint32_t kOffName      = 0x26;
        constexpr uint32_t kOffPath      = 0x28;

        std::vector<uint8_t> buf(0x8000);
        uint32_t needed = 0;
        long st = 0;
        for (;;)
        {
            st = q(reinterpret_cast<void*>(11), buf.data(),
                   static_cast<uint32_t>(buf.size()), &needed);
            if (st == 0)
                break;
            if (st != 0xC0000004L) // STATUS_INFO_LENGTH_MISMATCH
                return false;
            buf.resize(needed + 0x1000);
        }
        if (buf.size() < 8)
            return false;

        uint32_t count = *reinterpret_cast<uint32_t*>(buf.data());
        uint64_t tableBytes = (buf.size() - 8) / kModuleStride;
        if (count > tableBytes)
            count = static_cast<uint32_t>(tableBytes); // paranoia: never walk past buffer

        const uint8_t* base = buf.data() + 8;
        out.reserve(count);
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint8_t* e = base + static_cast<size_t>(i) * kModuleStride;
            ModuleInfo m;
            m.base = *reinterpret_cast<const uint64_t*>(e + kOffBase);
            m.size = *reinterpret_cast<const uint32_t*>(e + kOffSize);
            uint16_t nameOff = *reinterpret_cast<const uint16_t*>(e + kOffName);
            nameOff = (nameOff > 255) ? 255 : nameOff;
            const char* path = reinterpret_cast<const char*>(e + kOffPath);
            if (path[nameOff] == '\0')
                continue; // corrupt entry; skip rather than trust
            m.path.assign(path, path[nameOff] ? ::strnlen(path, 256) : 0);
            m.nameOffset = nameOff <= m.path.size() ? nameOff : m.path.size();
            out.push_back(std::move(m));
        }
        return true;
    }

    bool EnvironmentProbe::QueryModulesEx(std::vector<ModuleInfo>& out, bool& exStrideLinked,
                                          std::string* diag)
    {
        out.clear();
        exStrideLinked = false;
        auto fail = [&](const char* text)
        {
            if (diag)
                *diag = text;
            return false;
        };
        auto q = GetNtQuery();
        if (!q)
            return fail("ntdll NtQuerySystemInformation unresolved");

        // SystemModuleInformationEx (class 65, PHNT): RTL_PROCESS_MODULE_
        // INFORMATION_EX = class-11 entry + NextOffset pointer. The layout
        // ambiguity (contiguous stride vs linked walk) is resolved HERE by
        // reporting both readings; sizes/names stay the validator for which
        // interpretation the data supports. Same hostile bounds as above.
        //   EX entry: class-11 fields at +0x00..+0x127, NextOffset at +0x128
        //   (PVOID, 8 bytes); contiguous stride = 0x130 if packed.
        constexpr uint32_t kExStride = 0x130;
        constexpr uint32_t kBaseOff  = 0x10;  // inside BasicInfo (same layout)
        constexpr uint32_t kSizeOff  = 0x18;
        constexpr uint32_t kNameOff  = 0x26;
        constexpr uint32_t kPathOff  = 0x28;
        constexpr uint32_t kNextOff  = 0x128;
        constexpr size_t   kMaxEntries = 4096;

        std::vector<uint8_t> buf(0x8000);
        uint32_t needed = 0;
        long st = 0;
        for (;;)
        {
            st = q(reinterpret_cast<void*>(65), buf.data(),
                   static_cast<uint32_t>(buf.size()), &needed);
            if (st == 0)
                break;
            if (st != 0xC0000004L) // STATUS_INFO_LENGTH_MISMATCH
            {
                // Which error the class returns decides how the mechanism is
                // read: 0xC0000003 = class removed/invalid; 0xC0000032 /
                // 0x22 = access-filtered; anything else = recorded verbatim.
                if (diag)
                    *diag = "status 0x" + Hex32(static_cast<uint32_t>(st));
                return false;
            }
            buf.resize(needed + 0x1000);
        }
        if (buf.size() < 8)
            return fail("class-65 table under the header size");

        uint32_t rawCount = 0;
        uint32_t count = *reinterpret_cast<uint32_t*>(buf.data());
        if (count == 0)
        {
            if (diag)
                *diag = "class present but the returned table reports 0 entries";
            return false;
        }
        if (count > kMaxEntries)
        {
            rawCount = count;
            count = kMaxEntries;
        }
        else
            rawCount = count;

        out.reserve(count);
        const uint8_t* base = buf.data() + 8;
        const size_t   avail = buf.size() - 8;
        size_t cursor = 0;
        for (uint32_t i = 0; i < count && cursor + kExStride <= avail; ++i)
        {
            const uint8_t* e = base + cursor;
            ModuleInfo m;
            m.base = *reinterpret_cast<const uint64_t*>(e + kBaseOff);
            m.size = *reinterpret_cast<const uint32_t*>(e + kSizeOff);
            uint16_t nameOff = *reinterpret_cast<const uint16_t*>(e + kNameOff);
            nameOff = (nameOff > 255) ? 255 : nameOff;
            const char* path = reinterpret_cast<const char*>(e + kPathOff);
            if (path[nameOff] != '\0')
            {
                m.path.assign(path, ::strnlen(path, 256));
                m.nameOffset = nameOff <= m.path.size() ? nameOff : m.path.size();
                out.push_back(std::move(m));
            }
            // Stride arbitration: honor NextOffset when it points INSIDE the
            // buffer and lands on a plausible next entry; else contiguous.
            const uint64_t next = *reinterpret_cast<const uint64_t*>(e + kNextOff);
            size_t step = kExStride;
            if (next != 0 && next <= avail - cursor &&
                next >= kExStride && next % 4 == 0)
            {
                step = static_cast<size_t>(next);
                exStrideLinked = true;
            }
            cursor += step;
        }
        if (diag)
        {
            // Walk honesty note (printed on success too): raw header count vs
            // entries actually materialized — the two disagree exactly when
            // the recorded layout reading is wrong for that build.
            *diag = "raw-count=" + std::to_string(rawCount)
                  + " pushed=" + std::to_string(out.size());
        }
        return true;
    }

    bool EnvironmentProbe::QueryDriverBases(std::vector<ModuleInfo>& out,
                                            std::string* diag)
    {
        out.clear();

        // PsAPI EnumDeviceDrivers — documented wrapper around a different
        // internal channel than the raw class-11 query. Resolved at runtime;
        // absence (ancient psapi) = clean false, never a load-time dep.
        using EnumFn  = DWORD(__stdcall*)(LPVOID* lphModule, DWORD cbMax,
                                          LPDWORD lpcbNeeded);
        using NameFn  = DWORD(__stdcall*)(LPVOID imBase, LPWCH buffer,
                                          DWORD size);
        HMODULE ps = LoadLibraryW(L"psapi.dll");   // not loaded by default: handle gets it
        auto enumerate = ps
            ? reinterpret_cast<EnumFn>(reinterpret_cast<void*>(
                  GetProcAddress(ps, "EnumDeviceDrivers")))
            : nullptr;
        auto nameOf = ps
            ? reinterpret_cast<NameFn>(reinterpret_cast<void*>(
                  GetProcAddress(ps, "GetDeviceDriverFileNameW")))
            : nullptr;
        if (!enumerate)
        {
            if (diag)
                *diag = "psapi EnumDeviceDrivers unresolved";
            return false;
        }

        std::vector<LPVOID> bases(1024);
        DWORD got = 0;
        bool ok = enumerate(bases.data(),
                            static_cast<DWORD>(bases.size() * sizeof(LPVOID)), &got) != 0;
        if (!ok)
        {
            const DWORD err1 = GetLastError();
            // Retry grows ONLY on a credible cbNeeded (0 or a garbage value
            // would produce a bogus resize — the guarded-failure lesson).
            if (got != 0 && got <= 0x00100000u)
            {
                bases.resize(got / sizeof(LPVOID) + 64);
                ok = enumerate(bases.data(),
                               static_cast<DWORD>(bases.size() * sizeof(LPVOID)), &got) != 0;
            }
            if (!ok)
            {
                if (diag)
                    *diag = "EnumDeviceDrivers failed, Win32 error "
                            + std::to_string(err1);
                return false;
            }
        }
        const size_t n = std::min<size_t>(got / sizeof(LPVOID), bases.size());
        out.reserve(n);
        for (size_t i = 0; i < n; ++i)
        {
            ModuleInfo m;
            m.base = reinterpret_cast<uint64_t>(bases[i]);
            if (nameOf)
            {
                wchar_t wide[260 + 1] = {};
                if (nameOf(bases[i], wide, 260) != 0)
                {
                    // ANSI ctor in the ONE code page the driver table uses
                    // lowercase-insensitive matching downstream.
                    char narrow[260 + 1];
                    const int len = WideCharToMultiByte(CP_ACP, 0, wide, -1,
                                                        narrow, sizeof(narrow),
                                                        nullptr, nullptr);
                    if (len > 0)
                    {
                        m.path = narrow;
                        m.nameOffset = 0;
                        const size_t pos = m.path.find_last_of("\\");
                        m.nameOffset = (pos == std::string::npos) ? 0 : pos + 1;
                    }
                }
            }
            out.push_back(std::move(m));
        }
        return true;
    }

    bool EnvironmentProbe::FindModuleByPath(const std::string& needleLower, ModuleInfo& out)
    {
        std::vector<ModuleInfo> mods;
        if (!QueryModules(mods) || needleLower.empty())
            return false;
        const std::string needle = ToLower(needleLower);
        for (const ModuleInfo& m : mods)
        {
            if (ContainsLower(ToLower(m.path), needle))
            {
                out = m;
                return true;
            }
        }
        return false;
    }

} // namespace dl
