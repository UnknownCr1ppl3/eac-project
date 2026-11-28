#ifndef __DL_STAGING_DATA_H__
#define __DL_STAGING_DATA_H__

#include "Definitions.h"
#include "StagingPages.h"

#include <string>
#include <vector>

// Stage-[2] staged-content builder + push/verify planners, plus the stage-[5]
// offline half (entry-arg data staging). Everything here is host-side byte
// math over engine-owned staging; NO backend primitive is ever fired from
// this module — the plans are emitted for the probe-gated runner.
//
// BANKED DESIGN CONTRACT (opscan iteration #2 verdict, IoMngrBackend rung):
//   * the backend exposes NO kernel-VA provider: every MmGetPhysicalAddress
//     site converts a buffer the driver just allocated, feeding its own
//     firmware mailbox lanes (0x2FE0/0x3042/0x2F20 family) which the engine
//     FORBIDS. Therefore staging content lives in engine-owned AWE pages
//     (StagingPages) and kernel-side arrival happens through op3 phys-byte
//     writes only — the one transport that is live-verified on engine-owned
//     <4GB pages (AWE ladder).
//   * op6 mode5 / op7 / the 0x1C78 sequence lane / the CMOS+PS2+port+PCI op
//     family are NOT a copy primitive for anything the engine pushes.
//   * op is byte-granular: one u32 PA plus one byte per entry. Batching is
//     the runner's problem (255-op batch limit, '[batch 0x22E01C]' wire).
//
// LAYOUT CONTRACT (all offsets are staged-layout RVAs, u32):
//   [0 .. imageSize)   : the [3]-relocated, [4b]-applied image copy
//                        (page-granular zero padding carries the rest)
//   drObjRva  (0x40-aligned, immediately behind the image)
//     0x188-byte DRIVER_OBJECT template:
//       +0x00 Type  = 4 (IO_TYPE_DRIVER, Win10/11 convention)
//       +0x02 Size  = 0x188 (the x64 object size the entry contract names)
//       +0x08 DeviceObject = 0 (entry writes its own)
//       +0x18 DriverStart  = RUNTIME fill (staging kernel VA, exec-side)
//       +0x20 DriverSize   = image size
//       +0x28 DriverSection= 0 (loaded-image LDR record the loader has no
//                              honest value for; the entry path only stores
//                              the pointer, per map subject's main.cpp)
//       +0x38 DriverName   = UNICODE_STRING over drNameBufRva
//       +0x40  ... its Buffer = RUNTIME fill
//       +0x58 DriverInit   = RUNTIME fill (entry VA)
//       (+0x68 DriverUnload stays 0: kernel defaults, and the loader's own
//        persist machinery chooses its own unload story)
//       +0x88 MajorFunction[0x1C] all zero
//     The map subject's DriverEntry (Devo Driver main.cpp) performs exactly
//     `g_DriverObject = DriverObject; return EntryPoint();` — the entry
//     never dereferences the object and never reads RegistryPath at entry;
//     the template is the sanity belt for the wrapper/contract checks it
//     MIGHT see in later revisions, not a live dependency of today's bytes.
//   drNameUStr Rva: UNICODE_STRING (0x10 b) over the name buffer
//   drNameBuf Rva : L"\Driver\<basename>" wide, NUL terminated
//   regPathUStr Rva + regPathBuf Rva: same shape for the registry path the
//     engine builds from the service name; the entry contract keeps it in
//     the layout even though today's entry never reads it (design record).
//
// RUNTIME-FILL SLOTS: every stack slot whose value is a KERNEL VA that only
// exists at exec-prime time (the staging space's own runtime kernel VA is
// decided by the exec priming session, probe-gated). The plan records them
// here so the priming session has one auditable list to satisfy.

namespace dl
{
    enum class StagingOpKind : uint8_t
    {
        Write   = 0,   // op3 Write (byte goes kernel-side)
        Verify  = 1    // op3 Read  (readback compare against the expected byte)
    };

    struct StagingOp
    {
        StagingOpKind kind;         // write/verify
        MemMode       mode;         // Write or Read only, by kind
        uint64_t      pa;           // FULL PA (PFN<<12, u64: rows above
                                    // the u32 op3 wire route through the
                                    // TS write leg; the old u32 field
                                    // silently truncated high rows onto
                                    // random low pages - the "patched +
                                    // verified at the WRONG pages" bug)
        uint32_t      layoutRva;    // staged offset the byte belongs to
        uint8_t       value;        // expected byte (verified plan) or value
    };

    struct RuntimeFillSlot
    {
        uint32_t    rva;            // staged-layout offset of the FIELD
        uint8_t     len;            // 4 or 8 (the u64 fields use 8)
        const char* what;           // diagnostic label; static storage
    };

    struct StagingContent
    {
        std::vector<uint8_t> bytes;   // pageCount * 0x1000, layout-ready

        uint32_t pageCount      = 0;
        uint32_t imageSize      = 0;
        uint32_t entryRva       = 0;
        uint32_t drObjRva       = 0;
        uint32_t drNameUStrRva  = 0;
        uint32_t drNameBufRva   = 0;
        uint32_t regPathUStrRva = 0;
        uint32_t regPathBufRva  = 0;
        uint32_t imageSizeRva   = 0;  // where DriverSize was stamped

        std::vector<RuntimeFillSlot> runtimeFills;
    };

    class StagingData
    {
    public:
        // FILE -> IN-MEMORY image mapping (the push layout): headers + each
        // section's raw bytes copied to its VirtualAddress, everything else
        // zero. The staged content carries the LOADED image — code and data
        // sit at the RVAs the entry expects to run from, never at file
        // offsets. Runs AFTER [3]/[4b] on the file-layout copy (all fixups
        // and IAT writes happen there, where the audited pre-byte guards
        // search), before the staged layout build.
        // Loud contract: any dimension mismatch or overlap is a refusal,
        // never a truncation.
        static bool MapLoadedLayout(const uint8_t* fileBytes, size_t fileLen,
                                    uint32_t sizeOfImage,
                                    std::vector<uint8_t>& out,
                                    std::string& diag);

        // [2]+[5] build: page-granular layout of the image copy plus the
        // DRIVER_OBJECT/name/registry bytes, with the runtime-fill list.
        // imageBytes = the LOADED-layout image copy (MapLoadedLayout output;
        // size must match its sizeOfImage), entryRva from the validator
        // report. driverNameW/regPathW supplied by the runner; empty
        // driverNameW falls back to the "\Driver\<basename>" picture.
        static bool Build(const std::vector<uint8_t>& imageBytes,
                          uint32_t imageActualSize, uint32_t entryRva,
                          const std::wstring& driverNameW,
                          const std::wstring& regPathW,
                          StagingContent& out, std::string& diag);

        // copy staged content into the page views (+ store-flush protocol)
        static bool CommitToViews(const StagingContent& content,
                                  const std::vector<StagingPage>& pages,
                                  std::string& diag);

        // [2] push plan: op3 Write ops for EVERY staged byte (page order,
        // layout-RVA tracked), never touching somebody else's pages.
        // [2] verify plan: op3 Read ops for EVERY staged byte, expected =
        // the content byte, for readback comparison after the push.
        static bool BuildPlans(const StagingContent& content,
                               const std::vector<StagingPage>& pages,
                               std::vector<StagingOp>& pushOps,
                               std::vector<StagingOp>& verifyOps,
                               std::string& diag);
    };

} // namespace dl

#endif // __DL_STAGING_DATA_H__
