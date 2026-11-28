#ifndef __DL_IMPORT_AUDIT_H__
#define __DL_IMPORT_AUDIT_H__

// Stage 4 — imports, STATIC half (MapperEngine stage [4a]).
//
// Pure host-side image math, same hostile-input contract as the stage-[1]
// validator and stage-[3] relocator: every fetch bounds-checked, every walk
// bounded, fail-loud on anything structurally impossible. Never faults on
// arbitrary bytes.
//
// What it produces: the complete list of (dll, function | ordinal) the
// kernel-side resolver must serve, plus each IAT thunk's RVA — the exact
// write targets of stage [4b]. Nothing here resolves or writes anything;
// [4b] (kernel export walk via the exec leg) stays pending the stage-2
// memory plan. An absent import directory is a clean no-op result (the
// validator already Warns "stage 4 is a no-op" for that image).
//
// Layout note: this is the third reader of the file layout (validator,
// relocator precede it). All three mirror the same section rules on
// purpose; the offline suite pins the behavior agreement that matters.
// RVA -> raw follows the standard PE rules: headers identity-mapped, then
// sections by their own VirtualAddress / PointerToRawData, kNoRaw for
// virtual-only (.bss-like) spans.

#include <cstdint>
#include <string>
#include <vector>

namespace dl
{
    struct ImportItem
    {
        std::string dll;       // descriptor Name string (verbatim)
        std::string function;  // IMPORT_BY_NAME name; empty when by-ordinal
        uint32_t    thunkRva = 0;   // IAT slot RVA to patch in [4b]
        bool        byOrdinal = false; // imported by ordinal (no offline name)
        uint16_t    ordinal = 0;
    };

    struct ImportAuditResult
    {
        bool                     ok = true; // false = structural failure
        std::string              firstError; // set when !ok
        uint32_t                 descriptorCount = 0; // dlls walked
        uint32_t                 namedCount = 0;
        uint32_t                 ordinalCount = 0;
        std::vector<ImportItem>  items;      // thunk-array order
    };

    class ImportAudit
    {
    public:
        // Audit of in-memory file-layout bytes (engine stage [4a] path:
        // the same engine-private buffer stages [1]/[3] already vetted).
        static ImportAuditResult Run(const uint8_t* data, size_t size);
    };

} // namespace dl

#endif // __DL_IMPORT_AUDIT_H__
