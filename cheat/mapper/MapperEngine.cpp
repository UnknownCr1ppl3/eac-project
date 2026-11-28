#include "MapperEngine.h"
#include "ImageValidator.h"
#include "ImportAudit.h"
#include "IatPatch.h"
#include "Relocator.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace dl
{
    // The full offline pipeline. NO backend primitive is touched and nothing
    // is executed: stage [2]+'s wire plans are DATA for the probe-gated
    // runner, stage [5]'s exec invocation stays parked by the banked
    // gate (see MapperEngine.h design rung).
    uint32_t MapperEngine::PlanMap(const MapRequest& req, MapPlan& plan)
    {
        if (req.peImage.size() < 0x180)
            return 0xC000007Bu; // STATUS_INVALID_IMAGE_FORMAT

        // [1] Image validation — ImageValidator, real implementation:
        //     DOS/NT headers, section table + extents, alignment, entry
        //     point (+ prologue shape reportage), reloc directory walk
        //     (coverage = stage-3 RelocGuard input), TLS/callbacks,
        //     .pdata, checksum, cert/import/debug reportage. Every fetch
        //     is bounds-checked; a Fail verdict aborts before any primitive
        //     exists. The old inline stub rejected IMAGE_FILE_DLL images —
        //     most real .sys carry that flag, so the validator now accepts
        //     DLL-set and only warns when it is clear.
        ImageReport rep = ImageValidator::ValidateBytes(req.peImage.data(),
                                                        req.peImage.size());
        if (rep.HasFail())
            return 0xC000007Bu; // STATUS_INVALID_IMAGE_FORMAT (details in report findings)

        // The staged extent is the image's in-memory size (page-granular
        // layout contract): the raw file may be smaller (DISCARD halves).
        const uint32_t imageActualSize = rep.sizeOfImage;

        // Engine-private mutable copy: [3] mutates a buffer the caller never
        // sees, the staged copy carries THESE bytes (fixups + IAT already
        // applied), so the push plans and the entry-staging all work over a
        // single layout-true source. No second materialization pass.
        std::vector<uint8_t> img = req.peImage;

        // [2] staging — real implementation shape, kernel-free:
        //     (a) pages are CALLER-OWNED AWE (StagingPages), passed in;
        //     (b) StagingData::Build lays the image copy + DRIVER_OBJECT +
        //         names out over those pages' span and records runtime fills;
        //     (c) CommitToViews copies content into the views + flush;
        //     (d) BuildPlans emits the op3 write/verify wire plans.
        //     The arrival transport is op3 phys-byte ONLY: opscan-i2 banked
        //     that the backend exposes no kernel-VA provider and that op6/
        //     op7/0x1C78 are not engine copy paths (fires stay in the runner,
        //     in <=255-op batches against the [batch 0x22E01C] wire).
        StagingContent content;
        std::string diag;
        if (req.staging != nullptr && !req.staging->Owned())
            return 0xC00000BBu; // STATUS_DEVICE_NOT_READY (staging not acquired)

        // [3] Relocations — real implementation (Relocator): x64 .sys subset
        //     (ABSOLUTE skip / HIGHLOW / DIR64), validator-mirrored RVA->raw
        //     mapping, every fixup bounds-checked against the file-layout
        //     image. Out-of-buffer targets and unsupported entry types are
        //     fatal, even when stage [1] only warned about them.
        //
        // Delta the relocations apply: the RUNTIME base decision is the
        // exec-prime gate's (banked: the backend cannot convert a foreign
        // VA->PA, so the offline plan cannot predetermine a delta). Delta-0
        // today — the walk still validates the image structurally and keeps
        // the entry-count cross-check with stage [1] honest.
        const uint64_t newBase = rep.imageBase;               // delta-0
        RelocStats rs{};
        if (!Relocator::Apply(img.data(), img.size(), newBase, rs))
            return 0xC000007Bu; // STATUS_INVALID_IMAGE_FORMAT (reloc structure)

        // Cross-check the two independent walks — a stage-3 engine that can
        // disagree with its own validator is not allowed to proceed silently.
        // rep.relocEntryCount excludes ABSOLUTE pads, exactly like rs.entries
        // does once unknown==0 (Apply returns false above otherwise).
        if (rep.relocEntryCount != 0 && rs.entries != rep.relocEntryCount)
            return 0xC000007Bu; // STATUS_INVALID_IMAGE_FORMAT (walk disagreement)
        if (newBase != rep.imageBase && rs.entries == 0)
            return 0xC000007Bu; // moved an image that has zero fixups — refuse

        // [4a] Imports — static half (real implementation): audits and
        //      enumerates the import directory — every (dll, function | ordinal)
        //      the kernel-side resolver must serve, with each IAT thunk's RVA.
        //      Pure host-side image math under the same hostile-input contract;
        //      a structural failure aborts offline. [4b] resolves the names
        //      OFFLINE (ExportResolver: on-disk kernel image export RVAs +
        //      the PsAPI EnumDeviceDrivers anchor base — VM-verified 10/27),
        //      so the kernel's only import obligation is performing the IAT
        //      writes into the staged copy — no kernel reads are needed
        //      for resolution.
        ImportAuditResult ia = ImportAudit::Run(img.data(), img.size());
        if (!ia.ok)
            return 0xC000007Bu; // STATUS_INVALID_IMAGE_FORMAT (import structure)

        // [4b] Import resolution + IAT layout apply (real implementation,
        // fully offline): every audited thunk resolves against the caller's
        // catalog (on-disk export tables + canonical PsAPI bases), then the
        // resolved VAs are written into the [3]-mutated staging copy, per
        // slot guarded by the audited pre-bytes. Unresolved import /
        // apply refusal = loud stage abort; the wire only ever carries the
        // already-resolved IAT bytes downstream (stage-2 push plans + the
        // op3 verify leg ride the same staged layout).
        if (req.importAnchors != nullptr)
        {
            IatPatchReport ipr;
            if (!IatPatch::BuildPlan(img.data(), img.size(), ia,
                                     *req.importAnchors, ipr))
                return 0xC0000225u; // STATUS_NOT_FOUND (unresolved import)

            std::string applyErr;
            if (!IatPatch::ApplyStaging(img.data(), img.size(), ipr, applyErr))
                return 0xC0000225u; // STATUS_NOT_FOUND (plan/staging refusal)
        }

        // [5] Entry call — offline half (real implementation): page-granular
        //     staged layout = image copy + 0x188 DRIVER_OBJECT template +
        //     DriverName/RegistryPath UNICODE_STRINGs; every slot whose
        //     value is a runtime kernel VA is recorded (exec-prime fills),
        //     never faked. The entry's exec invocation = DL_EXEC_LEG_SYSCALL
        //     decision — NOT engaged here (probe-gated by contract).
        //
        // The staged content is the LOADED image (file->memory section map
        // of the [3]-relocated, [4b]-applied file-layout copy): the push
        // layout carries bytes at the RVAs the entry will run from, not at
        // file offsets. The [4b] guards searched the file layout — that is
        // where all mutation happened; the load map is a pure byte move.
        std::vector<uint8_t> loaded;
        if (!StagingData::MapLoadedLayout(img.data(), img.size(),
                                          imageActualSize, loaded, diag))
            return 0xC000007Bu; // STATUS_INVALID_IMAGE_FORMAT (loaded layout)

        // Stage-[5] sanity-record names (documented fallbacks; the data is
        // never fired from here, the runner passes the real service names).
        std::wstring driverName = req.driverNameW;
        std::wstring regPath    = req.registryPathW;
        if (driverName.empty())
            driverName = L"\\Driver\\DevoDriver";
        if (regPath.empty())
            regPath = L"\\Registry\\Machine\\System\\CurrentControlSet"
                      L"\\Services\\DevoDriver";

        if (!StagingData::Build(loaded, imageActualSize, rep.entryPointRva,
                                driverName, regPath,
                                content, diag))
            return 0xC000007Bu; // STATUS_INVALID_IMAGE_FORMAT (staged layout)

        plan.imageActualSize = imageActualSize;
        plan.entryRva        = rep.entryPointRva;
        plan.pageCount       = content.pageCount;
        plan.drObjRva        = content.drObjRva;
        plan.drNameUStrRva   = content.drNameUStrRva;
        plan.drNameBufRva    = content.drNameBufRva;
        plan.regPathUStrRva  = content.regPathUStrRva;
        plan.regPathBufRva   = content.regPathBufRva;
        plan.runtimeFills.clear();
        for (const RuntimeFillSlot& s : content.runtimeFills)
            plan.runtimeFills.push_back({ s.rva, s.len, s.what });

        // expose the committed staged bytes (exec-prime stage-2 diff base):
        if (req.committedOut != nullptr)
            *req.committedOut = content;

        // Wire plans exist only when the caller hands engine-owned pages in:
        // without staging the plan stays data-only (imports-relocated image
        // bytes still carry everything the exec-prime session needs).
        plan.keepImageResident =
            (req.residency == Residency::KeepResident) ||
            (DL_RESIDENCY_KEEP_IMAGE != 0);

        if (req.staging != nullptr)
        {
            // The caller's staging must cover the full staged span
            // (layout = image + DRIVER_OBJECT + strings); a partially
            // covered layout would push entry data the wire never wrote.
            if (req.staging->Count() < content.pageCount)
                return 0xC00000BBu; // STATUS_DEVICE_NOT_READY (staging too small)

            // [2c] commit the staged content into the engine-owned views.
            if (!StagingData::CommitToViews(content, req.staging->Pages(), diag))
                return 0xC00000BBu; // STATUS_DEVICE_NOT_READY (view commit refused)

            // [2d] push/verify emission (DATA; the runner fires op3 batches).
            // Skipped for exec-prime callers (emitWirePlans=false): they
            // never fire these rows, and the u32-PA emitter refuses the
            // unbounded staging the u64 wire legitimately draws.
            if (req.emitWirePlans &&
                !StagingData::BuildPlans(content, req.staging->Pages(),
                                         plan.pushOps, plan.verifyOps, diag))
                return 0xC00000BBu; // STATUS_DEVICE_NOT_READY (plan emission refused)
        }

        // [6] Residency — the plan names the release contract it obeys, the
        //     runner executes it probe-gated (keep-free-mimic release =
        //     StagingPages::FullRelease after entry success; keep-resident =
        //     ReleaseViews only). Nothing is released by the engine.
        //
        // [7] Scrub — the engine's part is the loud hygiene record (no
        //     kernel edits were performed and none are claimed):
        //     staged pages release contract + the zero-residue rule shape
        //     for every fire the runner performs. The mapped image handles
        //     its own PiDDBCacheTable/MmUnloadedDrivers hygiene at entry
        //     (Devo Driver MapperScrub), which the opscan-i2 verdict keeps
        //     outside this stage's reach (no general-write primitive).
        plan.hygieneNotes.clear();
        plan.hygieneNotes.push_back(
            "stage[7] notepad: no kernel-state scrub performed or claimed");
        plan.hygieneNotes.push_back(
            plan.keepImageResident
                ? "stage[6] contract: image pages stay PA-resident "
                  "(views may drop; PFNs locked, runner-gated)"
                : "stage[6] contract: keep-free-mimic - runner releases "
                  "staged PFNs after entry success (probe-gated)");
        if (!plan.pushOps.empty())
        {
            plan.hygieneNotes.push_back(
                "stage[2]/release rule: any push/verify batch failure "
                "aborts the run loudly; no exec-leg priming on a stage the "
                "backend failed to echo back");
        }

        return 0;
    }

    uint32_t MapperEngine::MapAndRun(IoMngrBackend& backend, const MapRequest& req)
    {
        (void)backend;

        // Conventional wire: the full offline pipeline [1..5][6][7] via
        // PlanMap, then the stage-[5] exec gate. The exec invocation of the
        // entry (the DL_EXEC_LEG_SYSCALL decision — the 0x134C driver-own
        // stub family by default) is NOT engaged from a library call: it
        // fires only under the runner's probe gates (WinDbg attached, CLI
        // fired) per the session's contract. This wire therefore completes
        // the plan and reports the exec-gate state loudly instead of
        // running an unprimed kernel call.
        MapPlan plan;
        const uint32_t st = PlanMap(req, plan);
        if (st != 0)
            return st;

        if (DL_EXEC_LEG_SYSCALL != 0)
        {
            // Documented fallback only; the built path stays 0. Nothing
            // fires either way from here.
            return 0xC000000Du; // STATUS_INVALID_PARAMETER (exec leg unprimed)
        }
        return 0xC0000002u; // STATUS_NOT_IMPLEMENTED (exec invocation probe-gated)
    }

} // namespace dl

