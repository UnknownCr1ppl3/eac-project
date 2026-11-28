#ifndef __DL_STAGING_PAGES_H__
#define __DL_STAGING_PAGES_H__

#include "Definitions.h"

// Stage-[2] staging provider: the ENGINE-OWNED physical pages the mapper
// stages into. Windows documented AWE mechanics only, exactly what the live
// AWE ladder (dl-runner probe 8) verified while sitting on this session's
// boots:
//
//   AllocateUserPhysicalPages   -> PFNs arrive in OUR array; that array IS
//                                  the PA bookkeeping the engine policy
//                                  names. No scan over unknown-ownership
//                                  pages ever happens: every PA this class
//                                  exposes is (PFN << 12) from that array.
//   VirtualAlloc(MEM_RESERVE |  -> the remap-capable region (MEM_PHYSICAL
//                MEM_PHYSICAL,    is the flag pair; plain MEM_RESERVE
//                PAGE_READWRITE)  refused MapUserPhysicalPages live, 87).
//   MapUserPhysicalPages        -> one 4KB user view per staged page: the
//                                  engine's staging-write channel.
//
// HARD CONSTRAINTS (banked, not advisory):
//   * WIRE WIDENING (u64 revision): the engine-OWNED staging pages and the
//     fire scratch page may sit at ANY physical address - the payload opens
//     both via MmMapIoSpace with the full 64-bit PA (movabs rcx,imm64 /
//     qword PFN-table entries), so Acquire takes an explicit maxPfn:
//     kUnboundedPfn for staging + fire scratch, kMaxStagingPfn ONLY for the
//     op6 window page (the vendor's dstPa field is u32 - the one page the
//     wire cannot widen). The allocator hands out whatever free pages it
//     wants, so Acquire() retrieves EACH page individually: alloc 1 page,
//     keep it when its PFN is under the caller's ceiling, free it and
//     re-draw otherwise (perPageAttempts budget per page). A whole-set
//     all-or-nothing policy was measured DEAD on a 32GB host (the sub-4GB
//     fraction of free RAM makes the per-set odds a lottery). Per-page
//     retrieval uses the same documented allocator, one page per call; a
//     final failure frees every page held so far (zero residue) and names
//     the posture in the diagnostic.
//   * KUSD (0x7FFE0000 class) is never targeted by anything this class
//     feeds: KUSD is source-only per the engine policy, and engine-owned
//     AWE pages cannot overlap it by construction.
//   * residency: FullRelease() faces the keep-free-mimic contract decision
//     recorded under DL_RESIDENCY_KEEP_IMAGE (Definitions.h): the plan
//     names the release call, the runner executes it probe-gated exactly
//     like every other fire.

#include <string>
#include <vector>

namespace dl
{
    // op6-window ceiling: the vendor dstPa field is u32, so the ONE page
    // used as the kernel-read window must satisfy PFN << 12 < 4GB.
    inline constexpr uint64_t kMaxStagingPfn = 0xFFFFFull;
    // Engine-owned pages with no wire ceiling (staging, fire scratch).
    inline constexpr uint64_t kUnboundedPfn  = ~uint64_t(0);
    inline constexpr size_t  kStagingPage    = 0x1000;

    struct StagingPage
    {
        uint64_t pfn  = 0;        // bookkeeping: allocator-returned PFN
        uint8_t* view = nullptr;  // mapped 4KB user view (may be unheld)
        uint64_t Pa() const { return pfn << 12; }
    };

    class StagingPages
    {
    public:
        StagingPages() = default;
        ~StagingPages() { ReleaseViews(); }
        StagingPages(const StagingPages&) = delete;
        StagingPages& operator=(const StagingPages&) = delete;

        // Per-page retrieval: pageCount pages, each drawn until it lands
        // under the caller's maxPfn ceiling (perPageAttempts draws per
        // page; each attempt is one documented allocator call; every
        // above-ceiling draw is freed immediately). kUnboundedPfn accepts
        // any page. Any final failure releases every page held so far -
        // the class never leaves a partial stage.
        static bool Acquire(size_t pageCount, size_t perPageAttempts,
                            uint64_t maxPfn,
                            StagingPages& out, std::string& diag);

        // Map every page into the reserve-view region (identity order): only
        // after this do views exist. Mapping failure aborts loudly and
        // leaves nothing half-mapped (zero residue contract).
        bool MapViews(std::string& diag);

        // Cache protocol for cross-cache-class coherence with the backend's
        // MmMapIoSpace(MmNonCached) windows: flush after user stores (before
        // kernel-side reads), flush after kernel-side stores (before our
        // loads). Live-ladder protocol, clflush + mfence per byte.
        static void FlushViewStore(uint8_t* view, size_t len);
        static void FlushViewLoad(uint8_t* view, size_t len);

        // residency step 1: drop the user views, keep the PFNs locked.
        void ReleaseViews();

        // residency step 2 (caller-side, probe-gated): free the PFNs and the
        // reserve region. Returns false when nothing was held.
        bool FullRelease(std::string& diag);

        bool                            ViewsMapped() const { return _reserve != nullptr; }
        bool                            Owned() const       { return !_pages.empty(); }
        size_t                          Count() const       { return _pages.size(); }
        const std::vector<StagingPage>& Pages() const       { return _pages; }

    private:
        std::vector<StagingPage> _pages;
        void*                    _reserve      = nullptr; // VirtualAlloc region
        size_t                   _reserveBytes = 0;
        std::vector<uintptr_t>   _pfns;        // bookkeeping copy for FreeUserPhysicalPages
    };

} // namespace dl

#endif // __DL_STAGING_PAGES_H__
