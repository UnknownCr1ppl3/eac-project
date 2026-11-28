#ifndef __DL_IAT_PATCH_H__
#define __DL_IAT_PATCH_H__

// Stage 4b — import resolution plan + IAT layout apply (engine stage [4b]).
//
// The checkpoint contract: import resolution happens OFFLINE (ExportResolver
// against the on-disk kernel images + PsAPI anchor bases — VM-verified
// 10/27), so the only stage-[4b] engineering is turning the audited thunks
// ([4a]) into the resolved writes. This module owns both halves:
//
//   BuildPlan  — offline dereference of every audited (dll, name | ordinal)
//                against an AUTHORITATIVE CATALOG (the caller supplies the
//                on-disk export tables + per-boot canonical bases; the
//                engine itself never touches disk). Forwarded exports are
//                chased through the catalog; a hop that leaves the catalog
//                is a loud refusal, never a guess.
//   ApplyStaging — writes the resolved VAs into the engine's file-layout
//                staging copy (the same bytes [3] already mutated, which
//                become the stage-[2] push payload). Self-verifying: each
//                slot must still carry its audited pre-bytes (the import
//                hint), so a wrong-image layout or a stale plan is detected
//                instead of silently corrupting random bytes.
//
// Kernel-side note (grounded in the AWE running design): the staged image
// lives on OUR OWN PFNs (AllocateUserPhysicalPages bookkeeping) while
// staging, so the apply happens through the user view and the KERNEL's
// [4b] obligation reduces to VERIFICATION — batched op3 PA read-backs of
// the staged slots compared against the plan (the read half of the
// identity roundtrip). No foreign VA->PA conversion is needed anywhere in
// [4b]; MmGetPhysicalAddress exposure stays a stage-[5]/exec-leg design
// item. That verify leg lands with stage [2]'s staging provider — this
// module deliberately stays backend-free so the offline suite can link it.
//
// Hostile-input contract, as with stages [1]/[3]/[4a]/[4b-resolution]:
// bounds-checked reads, hard caps, fail-loud structure checks — never
// faults on arbitrary bytes.

#include <cstdint>
#include <string>
#include <vector>

#include "ImportAudit.h"
#include "ExportResolver.h"

namespace dl
{
    // Authoritative resolution source for one importable image: the dll
    // name as the importee's descriptors spell it (matched
    // case-insensitively), the per-boot PsAPI anchor base, and that image's
    // on-disk export table. The catalog edits are validating: non-canonical
    // bases, failed tables, empty/duplicate names are refused at Add time.
    struct IatCatalogEntry
    {
        std::string dllName;    // import-descriptor spelling (verbatim)
        uint64_t    base = 0;   // canonical kernel VA (PsAPI anchor)
        ExportTable table;      // on-disk exports of that image
    };

    class IatCatalog
    {
    public:
        // Validates + stores. Refuses: empty name, duplicates (compared the
        // way the kernel loader compares module names — case-insensitive,
        // ".exe"/".dll" suffixes stripped: forward strings arrive bare),
        // !table.ok, non-canonical base.
        bool Add(IatCatalogEntry entry, std::string& err);
        // Case-insensitive descriptor-name lookup; null when absent.
        const IatCatalogEntry* Find(const std::string& dllName) const;
        size_t Size() const { return entries_.size(); }
        const std::vector<IatCatalogEntry>& Entries() const { return entries_; }

    private:
        std::vector<IatCatalogEntry> entries_;
    };

    // One resolved IAT slot write. exact copies for the
    // push payload and per-row diagnostics.
    struct IatSlotPatch
    {
        uint32_t    thunkRva = 0;       // import [4a] slot RVA (write target)
        uint64_t    targetVa = 0;       // final kernel VA of the resolved export
        uint64_t    expectedBackup = 0; // file-layout pre-bytes (audited hint)
        std::string dll;                // resolving image (post-chase)
        std::string function;           // resolving export (post-chase)
        uint32_t    hops = 0;           // forwarder hops chased (0 = direct)
    };

    struct IatPatchReport
    {
        bool        ok = false;
        std::string firstError;         // set when !ok
        uint32_t    namedResolved = 0;   // resolved via the name table
        uint32_t    ordinalResolved = 0; // resolved via Base-relative ordinal
        uint32_t    forwardChases = 0;   // forwarder hops banked
        std::vector<IatSlotPatch> patches;   // audit order
    };

    class IatPatch
    {
    public:
        // Canonical kernel VA check (address bits 63..47 all set): what the
        // PsAPI anchor bases and every resolved patch VA must satisfy.
        static bool CanonicalKernelVa(uint64_t va);

        // Stage [4b] resolution plan. Dense audit + catalog inputs; the
        // file image supplies slot pre-bytes (audited hint values).
        // Requires: audit with used/rva rows, every dll resolved to a
        // canonical-base catalog entry, bounded forwarder hops.
        static bool BuildPlan(const uint8_t* fileImage, size_t imageSize,
                              const ImportAuditResult& audit,
                              const IatCatalog& catalog,
                              IatPatchReport& out);

        // Writes the plan VAs into the file-layout staging copy. Each slot
        // is bounds-checked and must carry its exact expectedBackup bytes
        // on entry — refuses (with a distinct error) on a stale or
        // double-apply. ApplyStaging is per-plan, not idempotent.
        static bool ApplyStaging(uint8_t* stagingImage, size_t stagingSize,
                                 const IatPatchReport& plan,
                                 std::string& err);
    };

} // namespace dl

#endif // __DL_IAT_PATCH_H__
