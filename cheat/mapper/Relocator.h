#ifndef __DL_RELOCATOR_H__
#define __DL_RELOCATOR_H__

// Stage 3 — PE relocation application (MapperEngine stage [3]).
//
// Pure image math: bounds-checked, no kernel primitives. Runs on the HOST
// copy of the image BEFORE anything is pushed through a backend, so the
// push payload carries the fixups verbatim (materialization then needs no
// second pass through slow per-byte primitives).
//
// x64 .sys subset only: ABSOLUTE (skip), HIGHLOW (32-bit), DIR64 (64-bit).
// Anything else is a structural failure — the engine fails loud, never
// silently skips a fixup it doesn't understand.
//
// The NT-header ImageBase field is left untouched (loader semantics: the
// mapped copy's corrected pointers are what matter, not the preferred-base
// bookkeeping).
//
// Runs must be safe to point at ARBITRARY bytes (hostile/corrupt images):
// every fetch is bounds-checked and bounded like the stage-[1] validator,
// and the reloc-dir walk must never run past the directory size.

#include <cstdint>
#include <vector>

namespace dl
{
    struct RelocStats
    {
        uint32_t blocks   = 0;   // IMAGE_BASE_RELOCATION chunks walked
        uint32_t entries  = 0;   // applied fixups (highLow + dir64)
        uint32_t highLow  = 0;   // IMAGE_REL_BASED_HIGHLOW
        uint32_t dir64    = 0;   // IMAGE_REL_BASED_DIR64
        uint32_t absolute = 0;   // IMAGE_REL_BASED_ABSOLUTE padding skipped
        uint32_t outOfBuf = 0;   // fixup target outside the given buffer (fatal)
        uint32_t unknown  = 0;   // unsupported fixup type (fatal)
    };

    class Relocator
    {
    public:
        // Applies relocations for moving the image from its preferred base
        // (read from the buffer's own NT headers) to newBase. imageBytes must
        // cover the whole FILE-layout image. newBase == 0 means "no move"
        // (delta 0). A delta of 0 is a stat-building no-op used by the stage-2
        // preferred-base stub — the walker must still accept the image and
        // agree with the stage-[1] reloc coverage counts. Returns false on
        // structural failure: bad headers, non-resident reloc directory,
        // out-of-buffer fixup target, unsupported fixup type.
        static bool Apply(uint8_t* image, size_t imageBytes, uint64_t newBase,
                          RelocStats& stats);

        // Offline burn-in (--reloc): applies +delta to a scratch copy, heals
        // it back with the exact inverse, and requires byte-exact restoration
        // of the original bytes. Never touches the caller's buffer. On a
        // mismatch, *firstDiff (when provided) receives the offset of the
        // first divergent byte, and *healed (when provided) receives the
        // healed image for a diff-dump; both help the caller diagnose from
        // outside the lib. SIZE_MAX means the compare could not run.
        static bool SelfTest(const std::vector<uint8_t>& file, uint64_t delta,
                             RelocStats& fwd, RelocStats& back,
                             size_t* firstDiffOffset = nullptr,
                             std::vector<uint8_t>* healedOut = nullptr);
    };

} // namespace dl

#endif // __DL_RELOCATOR_H__
