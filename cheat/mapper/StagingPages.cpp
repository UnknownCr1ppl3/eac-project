#include "StagingPages.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <cstdio>
#include <intrin.h>

namespace dl
{
    // ---- helpers -------------------------------------------------------------

    static void EnablePrivilegeOnce(const wchar_t* name)
    {
        // Same one-shot the tester's probe 8 uses. Absence of the privilege
        // fails at AllocateUserPhysicalPages with 1314 and the diagnostic
        // names the remedy; this helper only keeps the surprise off the
        // happy path. Refuse-and-loud: nothing here disables protections.
        HANDLE tok = nullptr;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES, &tok))
            return;
        TOKEN_PRIVILEGES tp{};
        if (LookupPrivilegeValueW(nullptr, name, &tp.Privileges[0].Luid))
        {
            tp.PrivilegeCount = 1;
            tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
            AdjustTokenPrivileges(tok, FALSE, &tp, sizeof(tp), nullptr, nullptr);
        }
        CloseHandle(tok);
    }

    // ---- static API ----------------------------------------------------------

    bool StagingPages::Acquire(size_t pageCount, size_t perPageAttempts,
                               uint64_t maxPfn,
                               StagingPages& out, std::string& diag)
    {
        if (pageCount == 0 || pageCount > 0x10000)
        {
            char buf[128];
            std::snprintf(buf, sizeof(buf),
                          "staging page count %zu out of documented range", pageCount);
            diag = buf;
            return false;
        }
        if (maxPfn < kMaxStagingPfn)
        {
            diag = "staging maxPfn below the op6-window minimum";
            return false;
        }
        if (out.Owned())
        {
            diag = "staging already owned; refusing double acquire";
            return false;
        }

        EnablePrivilegeOnce(L"SeLockMemoryPrivilege");

        // PER-PAGE RETRIEVAL (policy revision banked on the 32GB dev-host
        // measurement): the allocator hands out whatever free pages it
        // wants, and the caller's maxPfn ceiling is the only acceptance
        // gate (kUnboundedPfn for engine-owned staging/scratch - the
        // payload opens those via 64-bit MmMapIoSpace; kMaxStagingPfn only
        // for the op6 window page, whose vendor dstPa field is u32).
        // Whole-set all-or-nothing acquires on a >4GB-RAM host are a
        // (sub-ceiling fraction)^pageCount lottery - measured DEAD (every
        // trial's first PFN was >= 0x314F33, four trials in a row).
        // Retrieving each page individually (alloc 1 -> keep if under the
        // ceiling -> free + re-draw otherwise) uses the same documented
        // allocator, once per attempt, with a per-page budget instead of a
        // per-set one. The engine's plan math never sees WHERE a PFN came
        // from — Pages() is the bookkeeping either way.
        std::vector<ULONG_PTR> held;
        held.reserve(pageCount);
        ULONG_PTR lowestDraw = ~ULONG_PTR(0);
        char buf[400];
        auto renege = [&held, &out](const char* why, std::string& diagOut)
        {
            if (!held.empty())
            {
                // Zero-residue: no page of the failed acquire stays held.
                ULONG_PTR dropped = held.size();
                FreeUserPhysicalPages(GetCurrentProcess(), &dropped,
                                      held.data());
            }
            out._pages.clear();
            out._pfns.clear();
            diagOut = why;
            return false;
        };

        for (size_t k = 0; k < pageCount; ++k)
        {
            bool landed = false;
            for (size_t attempt = 1; attempt <= perPageAttempts; ++attempt)
            {
                ULONG_PTR want  = 1;
                ULONG_PTR trial = 0;
                if (!AllocateUserPhysicalPages(GetCurrentProcess(), &want,
                                               &trial) || want != 1)
                {
                    const DWORD err = GetLastError();
                    std::snprintf(buf, sizeof(buf),
                                  "staging page %zu alloc FAIL (%lu) after "
                                  "%zu held page(s)%s",
                                  k, err, held.size(),
                                  err == ERROR_PRIVILEGE_NOT_HELD
                                      ? " 1314: run 'dl-runner.exe "
                                        "--grant-lockmem' once (elevated), "
                                        "then REBOOT"
                                      : "");
                    return renege(buf, diag);
                }
                if (trial <= maxPfn)
                {
                    held.push_back(trial);
                    landed = true;
                    break;
                }
                if (trial < lowestDraw)
                    lowestDraw = trial;   // allocator posture telemetry
                // Above the 4GB wire ceiling: free this draw and re-draw.
                ULONG_PTR dropped = 1;
                FreeUserPhysicalPages(GetCurrentProcess(), &dropped, &trial);
            }
            if (!landed)
            {
                MEMORYSTATUSEX mem{};
                mem.dwLength = sizeof(mem);
                GlobalMemoryStatusEx(&mem);
                std::snprintf(buf, sizeof(buf),
                              "staging page %zu never landed under the PFN "
                              "ceiling 0x%llX in %zu re-draws (lowest draw "
                              "PFN 0x%llX, total RAM %llu MB) - this boot's "
                              "free pool under the ceiling is dry. %s"
                              "%zu earlier page(s) released.",
                              k,
                              (unsigned long long)maxPfn, perPageAttempts,
                              lowestDraw == ~ULONG_PTR(0)
                                  ? 0ull : (unsigned long long)lowestDraw,
                              (unsigned long long)(mem.ullTotalPhys /
                                                   (1024 * 1024)),
                              maxPfn == kMaxStagingPfn
                                  ? "REBOOT and load EARLY after boot (fresh "
                                    "boot restores low free pages; big-RAM "
                                    "boxes drain them mid-session). "
                                  : "",
                              held.size());
                return renege(buf, diag);
            }
        }

        out._pages.assign(pageCount, StagingPage{});
        for (size_t i = 0; i < pageCount; ++i)
        {
            out._pages[i].pfn = held[i];
            out._pfns.push_back(static_cast<uintptr_t>(held[i]));
        }
        diag.clear();
        return true;
    }

    bool StagingPages::MapViews(std::string& diag)
    {
        if (_pages.empty())
        {
            diag = "staging not acquired";
            return false;
        }
        if (_reserve != nullptr)
        {
            diag = "staging views already mapped";
            return false;
        }
        const size_t total = _pages.size() * kStagingPage;
        void* reserve = VirtualAlloc(nullptr, total,
                                     MEM_RESERVE | MEM_PHYSICAL,
                                     PAGE_READWRITE);
        if (reserve == nullptr)
        {
            char buf[160];
            std::snprintf(buf, sizeof(buf),
                          "staging reserve (MEM_RESERVE|MEM_PHYSICAL) FAIL (%lu)",
                          GetLastError());
            diag = buf;
            return false;
        }
        auto* viewBase = static_cast<uint8_t*>(reserve);
        for (size_t i = 0; i < _pages.size(); ++i)
        {
            // MapUserPhysicalPages shapes the array as non-const ULONG_PTR*
            // (the ABI call clears it on some paths); our bookkeeping is a
            // const-interpretation pass over _pfns' storage.
            auto* pfnPtr = reinterpret_cast<ULONG_PTR*>(&_pfns[i]);
            if (!MapUserPhysicalPages(viewBase + i * kStagingPage,
                                      1, pfnPtr))
            {
                const DWORD err = GetLastError();
                for (size_t j = 0; j < i; ++j)
                    MapUserPhysicalPages(viewBase + j * kStagingPage,
                                         1, nullptr);
                VirtualFree(reserve, 0, MEM_RELEASE);
                char buf[160];
                std::snprintf(buf, sizeof(buf),
                              "staging view map FAIL page %zu (err %lu); "
                              "partial views released; PFNs stay held",
                              i, err);
                diag = buf;
                // Pages stay owned (Acquire state) so a retry can remap or a
                // FullRelease can clean up; no half-held residue shape.
                return false;
            }
            _pages[i].view = viewBase + i * kStagingPage;
        }
        _reserve = reserve;
        _reserveBytes = total;
        diag.clear();
        return true;
    }

    void StagingPages::FlushViewStore(uint8_t* view, size_t len)
    {
        for (size_t i = 0; i < len; ++i)
            _mm_clflush(view + i);
        _mm_mfence();
    }

    void StagingPages::FlushViewLoad(uint8_t* view, size_t len)
    {
        // Same barrier protocol: invalidate our stale lines so the
        // MmNonCached kernel writes are read fresh from DRAM.
        for (size_t i = 0; i < len; ++i)
            _mm_clflush(view + i);
        _mm_mfence();
    }

    void StagingPages::ReleaseViews()
    {
        if (_reserve == nullptr)
            return;
        for (StagingPage& p : _pages)
            p.view = nullptr;
        VirtualFree(_reserve, 0, MEM_RELEASE);
        _reserve = nullptr;
        _reserveBytes = 0;
    }

    bool StagingPages::FullRelease(std::string& diag)
    {
        ReleaseViews();
        if (_pfns.empty() || _pages.empty())
        {
            diag = "staging not owned";
            return false;
        }
        // FreeUserPhysicalPages shapes the array non-const and stops-on-mark
        // semantics live in the kernel only; our copy pass keeps the same
        // order and count as the Acquire set, so the shapes stay coherent.
        std::vector<ULONG_PTR> pfns(_pfns.size());
        for (size_t i = 0; i < _pfns.size(); ++i)
            pfns[i] = _pfns[i];
        ULONG_PTR held = pfns.size();
        const BOOL ok = FreeUserPhysicalPages(GetCurrentProcess(), &held,
                                              pfns.data());
        if (!ok || held != pfns.size())
        {
            char buf[160];
            std::snprintf(buf, sizeof(buf),
                          "staging PFN free FAIL (%lu, freed %zu/%zu)",
                          GetLastError(), static_cast<size_t>(held),
                          pfns.size());
            diag = buf;
            // Bookkeeping still dropped - do NOT leave a half-held stage
            // pretending to be owned.
            _pfns.clear();
            _pages.clear();
            return false;
        }
        _pfns.clear();
        _pages.clear();
        diag.clear();
        return true;
    }

} // namespace dl

