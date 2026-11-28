#ifndef __DL_IMAGE_VALIDATOR_H__
#define __DL_IMAGE_VALIDATOR_H__

// Stage 1 — static PE image validator (MapperEngine stage [1]).
//
// Pure static analysis: no services, no device I/O, no kernel primitives,
// no writes. Must be safe to point at ARBITRARY bytes (a corrupt or hostile
// image): every fetch is bounds-checked and every walk is bounded — the
// validator must never become the crash it is meant to prevent.
//
// Verdict semantics inside the report:
//   Ok   = fact established and consistent (reportage; see engine contract)
//   Warn = loadable, but noteworthy — later stages decide what to do
//   Fail = image is not mappable by this pipeline

#include <cstdint>
#include <string>
#include <vector>

namespace dl
{
    struct ImageFinding
    {
        enum class Verdict : uint8_t { Ok = 0, Warn = 1, Fail = 2 };

        const char* slot;     // stable machine tag, e.g. "format"
        Verdict     verdict;
        std::string detail;
    };

    struct ImageReport
    {
        std::string  path;                 // empty for byte-buffer input
        uint64_t     fileSize = 0;

        // Header facts (0 when not established).
        uint64_t     imageBase = 0;
        uint32_t     sizeOfImage = 0;
        uint32_t     sizeOfHeaders = 0;
        uint32_t     entryPointRva = 0;
        uint16_t     machine = 0;
        uint16_t     sectionCount = 0;
        uint16_t     subsystem = 0;
        uint32_t     characteristics = 0;

        // Reloc / exception / TLS facts (stage 3 / stage 5 inputs).
        uint32_t     relocChunkCount = 0;
        uint32_t     relocEntryCount = 0;    // non-ABSOLUTE entries (pads excluded)
        uint32_t     relocDir64Count = 0;    // type-10 fixups (the x64 norm)
        uint32_t     runtimeFunctionCount = 0;
        uint32_t     tlsCallbackCount = 0;

        // Integrity facts.
        uint32_t     checksumHeader = 0;
        uint32_t     checksumComputed = 0;
        std::string  pdbName;              // RSDS debug entry, may be empty

        std::vector<ImageFinding> findings;

        bool        HasFail() const;
        bool        HasWarn() const;
        const char* VerdictLine() const;   // "clean" / "warnings" / "FAILURES"
    };

    class ImageValidator
    {
    public:
        // Single whole-file read from disk (bounded), then the same audit.
        static ImageReport ValidateFile(const std::wstring& path);
        // Audit of in-memory bytes (engine stage [1] path: already-read image).
        static ImageReport ValidateBytes(const uint8_t* data, size_t size);

    private:
        static void Run(ImageReport& rep, const uint8_t* data, size_t size);
    };

} // namespace dl

#endif // __DL_IMAGE_VALIDATOR_H__
