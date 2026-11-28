#ifndef __DL_EXEC_SESSION_H__
#define __DL_EXEC_SESSION_H__

#include "Definitions.h"

#include <cstdint>
#include <string>
#include <vector>

// EXEC-SESSION: the productized exec-prime pipeline (the dl-runner
// --execprime flow, with every WinDbg-fed input AUTOMATED through the
// backend's own primitives). This is the ClientMode integration surface.
//
// Automation chain (no debugger required):
//   * ioManager base     - live module enum (staged-name needle, iomanager
//                          needle, SizeOfImage match, EnumDeviceDrivers
//                          fallback for the class-11 zero-base quirk)
//   * IAT function ptrs  - op6 mode-5 kernel-VA reads of the five slots
//                          (map/unmap/specify/free/getphys @ ioBase+rva)
//   * PTE base           - op6 read of nt!MmPteBase (per-build RVA from the
//                          offset pipeline; or pteBaseOverride)
//   * window/host PFNs   - op6 read of each VA's PTE in the self-map;
//                          PFN = (pte >> 12) & 0x000FFFFFFFFFF, present bit
//                          + <4GB ceiling validated (refuse loudly above)
//   * patch + full readback sweep, fire1 (alloc+alias+mirror+report),
//     stage2 delta/fills, fire2 (DriverEntry at the exec alias), restore
//     + readback, release. The residency flag drives the payload's
//     free-after-entry contract.
//
// The whole session is fail-loud: any gate refusal returns with error set
// and everything acquired is released (zero residue) and the window, if
// patched, is restored first.

namespace dl
{
    struct ExecSessionConfig
    {
        // The map subject: raw file bytes of the driver image.
        std::vector<uint8_t> subjectImage;

        // The backend driver file (ioManager.sys) on disk. Used for the
        // ledger + window pattern gate; the service is brought up from it
        // when the device is not already running.
        //
        // Alternative: leave this empty and set backendImage — the session
        // drops the bytes to a temp .sys itself (deleted on teardown), so
        // executables can embed the backend.
        std::string backendSysPath;

        // Embedded backend image (used when backendSysPath is empty).
        std::vector<uint8_t> backendImage;

        // ThrottleStop.sys write leg (optional; empty = off). The
        // ioManager op set is byte-granular and u32-capped (full audit,
        // 10/29): on big-RAM boxes the kernel places the image pages
        // above the wire and stage-1 cannot land via op3. When this
        // path is set, the session stages a second service from this
        // driver and routes every stage-1 row above 4GB through its
        // u64 physical write (already-decoded ABI; see
        // ThrottleStopBackend.h). Requires the MS vulnerable-driver
        // blocklist to be off (HVCI off satisfies it - same as the
        // ioManager leg's environment gate).
        std::string tsBackendSysPath;

        // Residency: true = the payload frees the contig block after the
        // entry returns (kdmapper's call-then-free contract; see
        // .dbg/KDMAPPER-POSTFREE-BSOD.md). false = keep resident.
        bool freeAfterEntry = true;

        // PTE self-map base. 0 = op6-read nt!MmPteBase (the ptewalk-validated
        // path on both machines). Requires mmPteBaseRva.
        uint64_t pteBaseOverride = 0;
        uint32_t mmPteBaseRva    = 0;

        // Running-kernel build gate: the session reads nt!NtBuildNumber
        // (rva) and refuses when it disagrees with winBuild - the mismatch
        // class is "offsets generated against another kernel than the one
        // running" (pending-update revert, copied offsets file).
        uint32_t ntBuildNumberRva = 0;
        uint32_t winBuild         = 0;

        // AWE per-page re-draw budget (staging acquire; see the posture
        // notes in StagingPages.h).
        size_t acquireAttempts = 4096;

        // Backend placement retries: on >4GB machines the kernel can place
        // ioManager's patch pages above the u32 PA wire; each retry cycles
        // the service for a fresh placement draw (no pressure tricks). The
        // per-attempt draw is low on big-RAM boxes - budget generously.
        uint32_t placementAttempts = 16;

        // Entry names (empty = the documented \Driver\DevoDriver defaults).
        std::wstring driverNameW;
        std::wstring registryPathW;

        // Optional per-stage log line sink (UTF-8).
        void (*log)(const char* line, void* ctx) = nullptr;
        void* logCtx = nullptr;
    };

    struct ExecSessionResult
    {
        bool mapped  = false;   // fire1 completed: image mirrored + reported
        bool entered = false;   // fire2 completed: DriverEntry returned
        long entryStatus   = 0; // fire2 completion status (entry echo)
        uint64_t execBase  = 0; // the reported exec-alias base
        bool windowRestored = true;
        bool serviceTornDown = true;
        std::string error;      // empty on full success
    };

    ExecSessionResult RunExecSession(const ExecSessionConfig& cfg);

} // namespace dl

#endif // __DL_EXEC_SESSION_H__
