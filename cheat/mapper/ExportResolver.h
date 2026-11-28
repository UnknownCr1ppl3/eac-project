#ifndef __DL_EXPORT_RESOLVER_H__
#define __DL_EXPORT_RESOLVER_H__

// Stage 4b — imports, kernel-side name resolution, STATIC preparation.
//
// The engine recovers the kernel's module bases USERMODE-side
// (EnumDeviceDrivers / PsAPI — verified live on the guest: privilege enabled,
// 192/192 real bases while raw class-11 stays redacted). Export RVAs are
// identical on disk and loaded, so
//
//     target VA = anchor base + on-disk export RVA
//
// and resolving an import needs NO kernel reads at all. The kernel's only
// [4b] obligation is performing the IAT writes — pending the stage-2 memory
// plan + exec-leg primitive.
//
// Hostile-input contract, as with stages [1]/[3]/[4a]: bounds-checked reads,
// hard caps, fail-loud structure checks — never faults on arbitrary bytes.
// Forwarded exports are detected and reported rather than resolved: their
// target lives in the FORWARD-TO image, which the caller resolves with that
// image's own table and base (forward strings carry no base of their own).

#include <cstdint>
#include <string>
#include <vector>

namespace dl
{
    struct ExportEntry
    {
        std::string name;        // export-name-table name (verbatim)
        uint32_t    rva = 0;     // function RVA inside this image (0 when forwarded)
        bool        forwarded = false;
        std::string forwardDll;  // forward string "dll.function", split at the
        std::string forwardFn;   // FIRST dot; both halves non-empty
    };

    struct ExportTable
    {
        bool        ok = false;
        std::string firstError;          // set when !ok
        std::string imageName;           // export-dir Name field (verbatim)
        uint32_t    ordinalBase = 0;     // IMAGE_EXPORT_DIRECTORY.Base
        uint32_t    functionCount = 0;
        uint32_t    namedCount = 0;
        uint32_t    forwarderCount = 0;
        uint32_t    exportDirRva = 0;    // forward-detection span (EAT entries
        uint32_t    exportDirSize = 0;   //  pointing inside it are forwards)
        std::vector<uint32_t>    functionRvas; // full EAT, host ordinal order
        std::vector<ExportEntry> entries;      // name-table order
    };

    struct ResolveOutcome
    {
        bool        ok = false;
        std::string firstError;    // "not found", "ordinal out of range", ...
        uint32_t    rva = 0;       // valid when ok
        bool        forwarded = false;
        std::string forwardDll, forwardFn; // set when forwarded (ok == false)
    };

    class ExportResolver
    {
    public:
        // Parses the export directory of in-memory ON-DISK image bytes.
        static ExportTable Load(const uint8_t* image, size_t bytes);
        // Exact-name resolution against a loaded table.
        static ResolveOutcome Resolve(const ExportTable& table,
                                      const std::string& name);
        // Absolute-ordinal resolution (the caller-visible ordinal, i.e.
        // Base-relative).
        static ResolveOutcome ResolveOrdinal(const ExportTable& table,
                                             uint16_t ordinal);
        // Internal forwarder split, exposed for the tester's multi-hop chase.
        static bool SplitForward(const std::string& forward,
                                 std::string& dll, std::string& fn);
    };

} // namespace dl

#endif // __DL_EXPORT_RESOLVER_H__
