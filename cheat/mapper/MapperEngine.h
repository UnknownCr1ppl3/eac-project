#ifndef __DL_MAPPER_ENGINE_H__
#define __DL_MAPPER_ENGINE_H__

#include "Definitions.h"
#include "IoMngrBackend.h"
#include "StagingData.h"
#include "StagingPages.h"

// The mapping engine. Owns the full pipeline:
//
//   acquire -> exploit-driver hygiene -> map image (sections/reloc/imports)
//   -> invoke entry  -> residency decision -> trace scrub
// Stage [1] is implemented by ImageValidator (ImageValidator.h); its Fail
// rows are the RelocGuard/header gates stages 3+ rely on.
//
// Architectural rules:
//  1. The engine never sees which backend it is running on (swappable legs).
//  2. All sections (incl. .bss) are zeroed before image materialization:
//     Devo Driver relies on zero-initialized statics (e.g. g_DriverObject).
//  3. A proper DRIVER_OBJECT and RegistryPath are built for the entry call
//     instead of kdmapper's fake-arg hack.
//  4. Residency is a documented contract under DL_RESIDENCY_KEEP_IMAGE (see
//     Definitions.h). Default = call-then-free, matching the shipped persist
//     machinery (.dbg/KDMAPPER-POSTFREE-BSOD.md).
//
// ==========================================================================
// STAGE-[2..7] DESIGN RUNG (settled this session on the opscan-i2 verdicts;
// implementation = PlanMap below; every kernel primitive is probe-gated and
// the runner executes the plans, never the engine):
//
//  [2] Staging      : engine-owned AWE pages <4GB (StagingPages). Content =
//                     [3]-mutated image copy + DRIVER_OBJECT template +
//                     DriverName/RegistryPath staging (StagingData::Build),
//                     committed to user views with the flush protocol.
//                     Arrival = op3 phys-byte writes ONLY (the one transport
//                     live-verified on engine-owned pages; op6/op7/0x1C78 are
//                     not engine copy paths by the rung's verdict), planned
//                     per byte and executed in <=255-op batches runner-side.
//                     Runtime base decision stays at the exec-prime gate.
//                     ACQUIRE POSTURE (measured, 32GB host / 32556 MB):
//                     per-page retrieval is the policy — whole-set
//                     all-or-nothing was measured DEAD (four trials in a
//                     row opened at PFN >= 0x314F33). The sub-4GB tail is
//                     thin and FLUCTUATES between runs: one run landed
//                     pages 0-1 in <=4096 draws each (min draw PFN
//                     0x1033A4 ~ 4.06GB), the next run landed NOTHING in
//                     16384 draws (min draw PFN 0x108D15 / 0x103CC0
//                     ~ 4.06-4.14GB, 1.2s wall). On this posture a full
//                     live stage is scheduling-bound, not code-bound;
//                     <=4GB hosts (the VM, where probe 8's AWE ladder was
//                     validated) are deterministic. The runner default
//                     budget is 4096 draws/page (--attempts N, 1..1048576);
//                     every above-ceiling draw is freed immediately, and a
//                     final failure frees every held page (zero residue)
//                     and prints the min-draw PFN + total RAM. Arrival
//                     contract unchanged: op3 phys-byte only; the u32
//                     dstPa ceiling (PFN <= 0xFFFFF) stands.
//  [2v] Verify      : op3 Read plan over the same bytes, compared inside
//                     the runner after the push. A mismatch is a LOUD
//                     abort - no exec-leg priming may touch a stage whose
//                     arrival the backend could not echo back.
//  [3] Relocations  : Relocator at the layout base; delta-0 today because
//                     the runtime base is decided at the exec-prime gate
//                     (opscan-i2: the backend cannot convert a foreign VA
//                     to a PA, so relocation delta changes belong to the
//                     runner's priming, never to the offline plan).
//  [4] Imports      : ImportAudit + IatPatch plan/apply onto the staged
//                     copy, resolved offline through ExportResolver +
//                     canonical PsAPI bases ([4b], committed d82bcac).
//  [5] Entry call   : offline half implemented (entry-arg staging: 0x188
//                     DRIVER_OBJECT, name + registry path UNICODE_STRINGs
//                     inside the staged layout, runtime-fill slots recorded
//                     in StagingContent::runtimeFills). The entry's exec
//                     invocation planning = ExecPrime (committed this
//                     session): the 0x134C window patch family + cave/
//                     handler-host payload + the two-fire mirror-into-contig
//                     design + the delta-at-A stage-2 plan, all offline and
//                     suite-pinned. The FIRING legs stay probe-gated by
//                     contract (WinDbg attached CLI gate — the --op6
//                     semantics today); nothing in the engine fires them.
//  [6] Residency    : per DL_RESIDENCY_KEEP_IMAGE. FreeAfterEntry: the
//                     runner's post-success FullRelease frees the PFNs
//                     (keep-free-mimic, .dbg/KDMAPPER-POSTFREE-BSOD.md).
//                     KeepResident: ReleaseViews only; PFNs stay locked.
//  [7] Scrub        : this engine's part is the loud hygiene plan: staged
//                     pages release contract, no kernel-scrub fabrication.
//                     PiDDBCacheTable/MmUnloadedDrivers scrubbing lives in
//                     the mapped image's own MapperScrub (Devo Driver),
//                     reached at entry time; engine-side kernel-state edits
//                     were refused by the opscan-i2 verdict (no reachable
//                     general-write primitive) and stay refused.
//
//  MapPlan carrying them is a DATA object: op push/verify lists, layout
//  records, runtime-fill slots, hygiene notes. It is runner-executable
//  probe-gated and engine-clone-safe (no kernel handles inside).

namespace dl
{
    enum class Residency
    {
        // call entry, then free image pages (kdmapper contract; the driver's
        // Persist::RelocateFn machinery was built around exactly this).
        FreeAfterEntry = 0,
        // keep image mapped for the lifetime of the process; be aware that AC
        // page scanners can find non-image-backed executable pool. Default off.
        KeepResident = 1
    };

    struct RuntimeFillSlotOut
    {
        uint32_t    rva;
        uint8_t     len;
        const char* what;
    };

    struct MapPlan
    {
        // engine pipeline status bookkeeping (stage -> what the plan has)
        uint32_t imageActualSize = 0;
        uint32_t entryRva        = 0;
        uint32_t pageCount       = 0;

        // staged layout records (= StagingContent)
        uint32_t drObjRva       = 0;
        uint32_t drNameUStrRva  = 0;
        uint32_t drNameBufRva   = 0;
        uint32_t regPathUStrRva = 0;
        uint32_t regPathBufRva  = 0;
        std::vector<RuntimeFillSlotOut> runtimeFills;

        // stage [2] wire plans (runner-executed, probe-gated)
        std::vector<StagingOp> pushOps;
        std::vector<StagingOp> verifyOps;

        // stage [6]: the release contract the runner must honor
        bool   keepImageResident = (DL_RESIDENCY_KEEP_IMAGE != 0);

        // stage [7]: hygiene plan in words (no kernel edits performed)
        std::vector<std::string> hygieneNotes;
    };

    struct MapRequest
    {
        std::vector<uint8_t> peImage;      // Driver file bytes with DISCARD sizes
        Residency residency = Residency::FreeAfterEntry;

        // Stage [4b] resolution anchors (OPTIONAL). The engine does no disk
        // IO of its own: the caller builds the catalog from on-disk kernel
        // images (ExportResolver::Load) + per-boot canonical PsAPI bases.
        // Null keeps the documented no-op behavior (stage-2 memory plan +
        // staging provider pending, kernel-side verify leg parked with it).
        const class IatCatalog* importAnchors = nullptr;

        // Stage-[2] staging: engine-owned AWE pages (StagingPages) acquired
        // and view-mapped by the CALLER, passed in for the engine to commit
        // staged content into and to build the push/verify plans against
        // (Pages() is the PA bookkeeping). Null = no staging (data-only
        // pipeline; MapPlan carries no wire plans).
        class StagingPages* staging = nullptr;

        // Wire-plan emission switch: when true (legacy MapperEngine flow),
        // PlanMap emits the op3 push/verify rows into the plan. The
        // exec-prime session must set FALSE - it never fires those rows
        // (stage2 diffs apply through the views), and the emitter refuses
        // pages above the legacy u32 wire, which real (unbounded) exec-
        // prime staging legitimately exceeds.
        bool emitWirePlans = true;

        // Optional out: when non-null, PlanMap copies its committed staged
        // content (the EXACT bytes the engine built - [3] relocs, [4b]
        // resolved IAT, fills) into *committedOut. Consumers that need the
        // committed truth (exec-prime stage-2 diffing) MUST use this - a
        // rebuild from the raw file bytes would zero the resolved IAT
        // thunks (fire #12).
        struct StagingContent* committedOut = nullptr;

        // Stage-[5] entry data the staged DRIVER_OBJECT should carry. Empty
        // driver name falls back to the "\Driver\DevoDriver" picture and an
        // empty registry path to "\Registry\...\Services\DevoDriver" (the
        // documented sanity-record defaults; the runner passes real names).
        std::wstring driverNameW;
        std::wstring registryPathW;
    };

    class MapperEngine
    {
    public:
        MapperEngine() = default;

        // Conventional wire: performs the whole chain for one image.
        // Returns NTSTATUS-like 0 on success.
        uint32_t MapAndRun(IoMngrBackend& backend, const MapRequest& req);

        // The offline pipeline [1..5][6][7]: full planning WITHOUT any
        // backend primitive and WITHOUT firing. Staged content is committed
        // into req.staging's OWNED views (user-VA work only, no kernel IO),
        // the wire plans are emitted into plan (runner-side, probe-gated
        // execution), runtime-fill slots are recorded for the exec-prime
        // session. Returns NTSTATUS-like 0 on a complete plan.
        uint32_t PlanMap(const MapRequest& req, MapPlan& plan);
    };

} // namespace dl

#endif // __DL_MAPPER_ENGINE_H__
