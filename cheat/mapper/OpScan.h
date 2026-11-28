#ifndef __DL_OP_SCAN_H__
#define __DL_OP_SCAN_H__

// Stage-2 reconnaissance — STATIC dispatch audit of a vendor driver image.
//
// Purpose: enumerate the DeviceControl / batch sub-op surface WITHOUT any
// live fire. The stage-2 memory plan needs to know what the backend can do
// before anything trusts it (pool alloc? VA->PA? write-VA? exec?), and the
// answer is in the image we OWN — reading the dispatch decoder statically
// is the cheapest no-VM-risk path to the truth.
//
// What it produces:
//   - the full import/IAT surface (thunk RVA -> dll!fn), reused from [4a];
//   - annotated byte-level decode of the banked code anchors (the op6
//     helper and the batch executor) so future probes cite real, in-image
//     RVAs rather than VM-observed folklore;
//   - every ioctl-code immediate found in executable bytes with the
//     dispatch case each `je/sub eax` chain leads to (compiled switch on
//     CTL_CODE(0x22, fn, ...) — byte 2 == 0x22, byte 3 == 0x00);
//   - one-level follow of each dispatch case (w Morse case handler window)
//     with its IAT calls resolved, so op-table enumeration becomes a table
//     of {code -> case RVA -> touched helpers}.
//
// Decode-only contract: no writes, no services, no device I/O, no kernel
// touches. Hostile-input discipline identical to stages [1]/[3]/[4a]:
// every fetch bounds-checked, decode walks bounded per window, unknown
// opcode stops THAT window loudly (marked, partial lines kept), faults are
// structurally impossible.

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace dl
{
    struct OpLine
    {
        uint32_t rva = 0;          // RVA of the instruction start
        std::string bytes;         // hex of the instruction bytes (cap 15)
        std::string mnem;          // lowercase mnemonic-lite
        uint32_t jccTarget = 0;    // 0 = none; else rel-jmp/jcc absolute target
    };

    struct OpCallSite
    {
        uint32_t siteRva = 0;      // RVA of the call/jmp instruction
        uint32_t targetRva = 0;    // absolute RVA reached
        uint32_t iatRva = 0;       // IAT slot resolved (0 = none)
        std::string name;          // "dll!fn" when IAT-resolved
        bool iat = false;          // target was an IAT slot (FF-group)
    };

    struct OpWindow
    {
        uint32_t startRva = 0;
        uint32_t byteCap = 0;      // requested decode length
        uint32_t bytesDecoded = 0;
        bool complete = false;     // walked the whole cap (may end on ret/pad)
        std::string stoppedReason; // set when !complete
        std::vector<OpLine> lines;
        std::vector<OpCallSite> calls;   // IAT-resolved call/jmp sites
    };

    struct IoctlCase
    {
        uint32_t code = 0;         // full ioctl value, e.g. 0x22E018
        uint32_t compareRva = 0;   // RVA of the imm32 in the dispatch test
        uint32_t instrRva = 0;     // RVA of the instruction start (aligned walk seat)
        uint32_t caseRva = 0;      // je/jne target (0 = not followable)
        std::string rawContext;    // hex bytes around the compare
    };

    struct OpScanResult
    {
        bool ok = true;
        std::string firstError;

        uint64_t imageBase = 0;
        uint32_t sizeOfImage = 0;
        uint32_t entryRva = 0;

        // Executable sections (name -> VA/size) for context lines.
        struct Section { std::string name; uint32_t rva = 0; uint32_t size = 0; };
        std::vector<Section> execSections;
        std::vector<Section> allSections; // rva->name map for reporting

        // thunks IAT RVA -> "dll!fn" (from the ImportAudit integration).
        std::map<uint32_t, std::string> iatNames;

        std::vector<IoctlCase> ioctlCases;

        OpWindow helper;     // banked op6 helper anchor
        OpWindow executor;   // banked batch executor anchor
        OpWindow dispatch;   // ioctl-chain window
        std::vector<OpWindow> cases; // one window per caseRva
    };

    class OpScan
    {
    public:
        // Whole-file read then the audit (tester path).
        static OpScanResult ScanFile(const std::wstring& path);
        // Audit of in-memory bytes (offline; engine may call it offline too).
        static OpScanResult Run(const uint8_t* data, size_t size);

    private:
        static void Run(OpScanResult& rep, const uint8_t* data, size_t size);
    };

} // namespace dl

#endif // __DL_OP_SCAN_H__
