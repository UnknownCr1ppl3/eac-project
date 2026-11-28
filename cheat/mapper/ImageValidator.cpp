// ImageValidator.cpp — MapperEngine stage [1] implementation.
//
// Everything here is read-only static analysis. NTSTATUS-like gating is done
// by the caller (MapperEngine): this module reports facts and verdicts.
//
// Hostile-input contract: no read happens without a bounds check, no walk
// happens without a hard iteration cap. Worst case is a report full of
// Fail rows — never a fault.

#include "ImageValidator.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <cstddef>

namespace dl
{
    bool ImageReport::HasFail() const
    {
        for (const auto& f : findings)
            if (f.verdict == ImageFinding::Verdict::Fail)
                return true;
        return false;
    }

    bool ImageReport::HasWarn() const
    {
        for (const auto& f : findings)
            if (f.verdict == ImageFinding::Verdict::Warn)
                return true;
        return false;
    }

    const char* ImageReport::VerdictLine() const
    {
        if (HasFail())
            return "FAILURES";
        return HasWarn() ? "warnings" : "clean";
    }

    namespace
    {
        using V = ImageFinding::Verdict;

        // Sanity caps — all walks are bounded so a corrupt directory cannot
        // spin the validator.
        constexpr uint64_t kMaxFileBytes    = 0x08000000u;   // 128 MB file cap
        constexpr uint32_t kMaxImageSize    = 0x08000000u;   // 128 MB map cap
        constexpr uint32_t kMaxSections     = 96;
        constexpr uint32_t kMaxRelocChunks  = 8192;
        constexpr uint32_t kMaxTlsCallbacks = 128;
        constexpr uint32_t kMaxDirectoryEntries = 1048576;
        constexpr size_t   kMaxPdbNameBytes = 4096;
        constexpr uint32_t kNumDataDirs     = 16;

        enum
        {
            DirExport     = 0,
            DirImport     = 1,
            DirResource   = 2,
            DirException  = 3,
            DirSecurity   = 4,
            DirReloc      = 5,
            DirDebug      = 6,
            DirTls        = 9
        };

        // Bounds-checked cursor over the file bytes.
        struct Cursor
        {
            const uint8_t* p = nullptr;
            size_t         n = 0;

            bool Bytes(size_t off, size_t len, const uint8_t** out) const
            {
                if (!p || off > n || len > n - off)
                    return false;
                *out = p + off;
                return true;
            }
            bool U8(size_t off, uint8_t* v) const
            {
                const uint8_t* q;
                if (!Bytes(off, 1, &q)) return false;
                *v = q[0];
                return true;
            }
            bool U16(size_t off, uint16_t* v) const
            {
                const uint8_t* q;
                if (!Bytes(off, 2, &q)) return false;
                std::memcpy(v, q, 2);
                return true;
            }
            bool U32(size_t off, uint32_t* v) const
            {
                const uint8_t* q;
                if (!Bytes(off, 4, &q)) return false;
                std::memcpy(v, q, 4);
                return true;
            }
            bool U64(size_t off, uint64_t* v) const
            {
                const uint8_t* q;
                if (!Bytes(off, 8, &q)) return false;
                std::memcpy(v, q, 8);
                return true;
            }
        };

        // Per-dimension accumulator: upgrades severity, last equal-level note
        // carries the detail. Emits exactly one finding per slot.
        struct Check
        {
            V           verdict = V::Ok;
            std::string detail;

            void Note(V nv, const std::string& nd)
            {
                if (uint8_t(nv) >= uint8_t(verdict))
                {
                    verdict = nv;
                    detail  = nd;
                }
            }
            void Emit(std::vector<ImageFinding>& out, const char* slot) const
            {
                out.push_back({ slot, verdict, detail.empty() ? std::string("ok") : detail });
            }
        };

        std::string F(const char* fmt, ...)
        {
            char buf[288];
            va_list a;
            va_start(a, fmt);
            _vsnprintf_s(buf, sizeof(buf), _TRUNCATE, fmt, a);
            va_end(a);
            return std::string(buf);
        }

        bool IsPow2(uint32_t v) { return v != 0 && (v & (v - 1)) == 0; }

        uint64_t RoundUpU64(uint64_t v, uint32_t a)
        {
            if (a == 0)
                return v;
            return (v + a - 1) / a * a;
        }

        // PE checksum (imagehlp "imagesum" order): 16-bit LE word stream with
        // carry fold, the two words of the header CheckSum field excluded.
        uint32_t PeChecksum(const uint8_t* d, size_t n, size_t skipWordByteOff)
        {
            uint32_t sum = 0;
            size_t   words = n / 2;
            for (size_t i = 0; i < words; ++i)
            {
                if (i * 2 == skipWordByteOff || i * 2 == skipWordByteOff + 2)
                    continue;
                uint16_t v;
                std::memcpy(&v, d + i * 2, 2);
                sum += v;
                sum = (sum & 0xFFFFu) + (sum >> 16);
            }
            if (n & 1)
            {
                sum += d[n - 1];
                sum = (sum & 0xFFFFu) + (sum >> 16);
            }
            sum = (sum >> 16) + (sum & 0xFFFFu);
            sum += (sum >> 16);
            return (sum & 0xFFFFu) + static_cast<uint32_t>(n);
        }

        size_t kNoRaw = size_t(-1);

        struct Section
        {
            std::string name;
            uint32_t    va = 0;
            uint32_t    vSize = 0;
            uint32_t    raw = 0;
            uint32_t    rawSize = 0;
            uint32_t    chars = 0;
            uint64_t    mapEnd = 0;   // VA + rounded effective mapped size
        };

        // RVA -> raw file offset (headers are identity-mapped in a standard
        // PE; sections follow their own PointerToRawData). Returns kNoRaw
        // when the bytes are not materialized in the file (.bss-like spans).
        size_t RvaToRaw(const std::vector<Section>& secs, uint32_t sizeOfHeaders,
                        uint32_t rva, size_t length = 1)
        {
            if (rva < sizeOfHeaders)
                return length <= size_t(sizeOfHeaders - rva) ? size_t(rva) : kNoRaw;
            for (const Section& s : secs)
            {
                const uint64_t eff = s.vSize ? s.vSize : s.rawSize;
                if (rva >= s.va && uint64_t(rva) - s.va < eff)
                {
                    const uint64_t delta = uint64_t(rva) - s.va;
                    if (delta >= s.rawSize || length > s.rawSize - delta || length > eff - delta)
                        return kNoRaw;    // virtual-only range (zero-fill / bss)
                    return size_t(s.raw) + delta;
                }
            }
            return kNoRaw;
        }

        std::string SecName(const uint8_t* raw8)
        {
            std::string s;
            s.reserve(9);
            for (int i = 0; i < 8; ++i)
            {
                uint8_t ch = raw8[i];
                if (ch == 0)
                    break;
                s.push_back((ch < 0x20 || ch > 0x7E) ? '?' : char(ch));
            }
            if (s.empty())
                s = "(unnamed)";
            return s;
        }

        // Entry-point prologue classification (reportage for stage 5 — the
        // exec leg call-shape audit wants to know what kind of prologue it
        // will be stepping through).
        std::string ClassifyEpPrologue(const uint8_t* b, size_t n)
        {
            if (n >= 4 && b[0] == 0x48 && b[1] == 0x89 && b[2] == 0x5C && b[3] == 0x24)
                return "msvc mov [rsp+X],rbx";
            if (n >= 4 && b[0] == 0x4C && b[1] == 0x89 && b[3] == 0x24)
                return "msvc mov [rsp+X],r8..r15";
            if (n >= 3 && b[0] == 0x48 && b[1] == 0x8B && b[2] == 0xC4)
                return "msvc mov rax,rsp frame";
            if (n >= 3 && b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC)
                return "msvc sub rsp,X";
            if (n >= 1 && b[0] >= 0x50 && b[0] <= 0x57)
                return "push single-reg";
            if (n >= 2 && (b[0] & 0xFE) == 0x40 && b[1] >= 0x50 && b[1] <= 0x57)
                return "rex push single-reg";
            return "unclassified";
        }

        bool ReadDir(const Cursor& c, uint32_t dirBase, uint32_t numRva, uint32_t idx,
                     uint32_t* rva, uint32_t* size)
        {
            *rva = 0;
            *size = 0;
            if (idx >= kNumDataDirs || idx >= numRva)
                return false;    // directory absent by NumberOfRvaAndSizes
            return c.U32(dirBase + idx * 8, rva) &&
                   c.U32(dirBase + idx * 8 + 4, size);
        }

        void RunAudit(ImageReport& rep, const uint8_t* data, size_t size)
        {
            const Cursor c{ data, size };

            // ---- format ----------------------------------------------------------------
            if (size < 0x40)
            {
                rep.findings.push_back({ "format", V::Fail, "file smaller than a DOS header" });
                return;
            }
            uint16_t mz = 0;
            c.U16(0, &mz);
            if (mz != 0x5A4D)
            {
                rep.findings.push_back({ "format", V::Fail, "MZ signature missing" });
                return;
            }
            uint32_t lfanew = 0;
            c.U32(0x3C, &lfanew);
            const uint8_t* ntBytes = nullptr;
            if (lfanew < sizeof(IMAGE_DOS_HEADER) ||
                !c.Bytes(size_t(lfanew), sizeof(IMAGE_NT_HEADERS64), &ntBytes))
            {
                rep.findings.push_back({ "format", V::Fail,
                    F("NT header (need 0x108 bytes at 0x%X) outside file", lfanew) });
                return;
            }
            uint32_t peSig = 0;
            c.U32(lfanew, &peSig);
            if (peSig != 0x00004550)
            {
                rep.findings.push_back({ "format", V::Fail, "PE\\0\\0 signature missing" });
                return;
            }

            // FileHeader
            uint16_t machine = 0, numSections = 0, sizeOfOpt = 0, fileChars = 0;
            uint32_t timeStamp = 0;
            c.U16(lfanew + 4, &machine);
            c.U16(lfanew + 6, &numSections);
            c.U32(lfanew + 8, &timeStamp);
            c.U16(lfanew + 20, &sizeOfOpt);
            c.U16(lfanew + 22, &fileChars);

            Check fmt, align, shdr, ssec, ep, reloc, exdir, tls, dbg, icert, iimp, chkSum;
            Check machc, subsysc, imgsz, charsc;

            // PE32+ / x64 gates (kernel-image contract).
            uint16_t optMagic = 0;
            c.U16(lfanew + 0x18, &optMagic);
            if (optMagic != IMAGE_NT_OPTIONAL_HDR64_MAGIC ||
                sizeOfOpt != sizeof(IMAGE_OPTIONAL_HEADER64))
            {
                rep.findings.push_back({ "format", V::Fail,
                    F("not a PE32+ layout (magic 0x%X, SizeOfOptionalHeader 0x%X)",
                      optMagic, sizeOfOpt) });
                return;
            }
            fmt.Note(V::Ok, "MZ + PE32+ layout, NT header inside file");
            // fmt emits at the end of the audit so late notes (NumberOfRvaAndSizes
            // etc.) are not dropped; early-Fail exits push their own rows.

            rep.machine = machine;
            rep.sectionCount = numSections;
            if (machine != IMAGE_FILE_MACHINE_AMD64)
                machc.Note(V::Fail, F("machine 0x%04X — x64 kernel image required", machine));
            machc.Emit(rep.findings, "mach");

            const uint32_t optOff = lfanew + 0x18;
            uint32_t epRva = 0;
            uint64_t imageBase = 0;
            uint32_t sectAlign = 0, fileAlign = 0;
            uint32_t sizeOfImage = 0, sizeOfHeaders = 0, checksumHdr = 0, numRva = 0;
            uint16_t subsystem = 0, dllChars = 0;
            c.U32(optOff + 0x10, &epRva);
            c.U64(optOff + 0x18, &imageBase);
            c.U32(optOff + 0x20, &sectAlign);
            c.U32(optOff + 0x24, &fileAlign);
            // NOTE: the SIX version WORDs occupy 0x28..0x33 (MajorOS, MajorImage,
            // MajorSubsystem, MinorSubsystem + the OS/image minor pairs) —
            // after them is 4 bytes later than the classic PE32 recitation.
            c.U32(optOff + 0x38, &sizeOfImage);
            c.U32(optOff + 0x3C, &sizeOfHeaders);
            c.U32(optOff + 0x40, &checksumHdr);
            c.U16(optOff + 0x44, &subsystem);
            c.U16(optOff + 0x46, &dllChars);
            // Use the SDK layout, as the relocation reader does. In PE32+,
            // opt+0x68 is LoaderFlags; the directory count is at opt+0x6C.
            c.U32(optOff + offsetof(IMAGE_OPTIONAL_HEADER64, NumberOfRvaAndSizes), &numRva);
            const uint32_t dirBase = optOff + uint32_t(offsetof(IMAGE_OPTIONAL_HEADER64, DataDirectory));
            if (numRva > kNumDataDirs)
            {
                rep.findings.push_back({ "format", V::Fail,
                    "directory count exceeds the optional header's storage" });
                return;
            }

            rep.imageBase      = imageBase;
            rep.sizeOfImage    = sizeOfImage;
            rep.sizeOfHeaders  = sizeOfHeaders;
            rep.entryPointRva  = epRva;
            rep.subsystem      = subsystem;
            rep.characteristics = uint32_t(fileChars) | (uint32_t(dllChars) << 16);

            // subsystem / characteristics (IMAGE_FILE_DLL is EXPECTED on .sys —
            // the old inline stub rejected DLL-set images, which is backwards).
            if (subsystem != IMAGE_SUBSYSTEM_NATIVE)
                subsysc.Note(V::Fail, F("subsystem %u — native (1) required for a kernel image", subsystem));
            else
                subsysc.Note(V::Ok, "subsystem native");
            subsysc.Emit(rep.findings, "subsys");

            if ((fileChars & IMAGE_FILE_EXECUTABLE_IMAGE) == 0)
                charsc.Note(V::Fail, "IMAGE_FILE_EXECUTABLE_IMAGE clear");
            if ((fileChars & IMAGE_FILE_DLL) == 0)
                charsc.Note(V::Warn, "IMAGE_FILE_DLL clear (unusual for .sys, loadable)");
            if ((fileChars & IMAGE_FILE_RELOCS_STRIPPED) != 0)
                charsc.Note(V::Fail, "IMAGE_FILE_RELOCS_STRIPPED — a runtime-based kernel map needs relocs");
            if (charsc.detail.empty())
                charsc.Note(V::Ok, F("chars 0x%04X, dllchars 0x%04X", fileChars, dllChars));
            charsc.Emit(rep.findings, "chars");

            // Alignments (mostly Warn: linkers emit these right, hand-built
            // images may not).
            if (!IsPow2(fileAlign) || fileAlign < 512 || fileAlign > 65536)
                align.Note(V::Warn, F("FileAlignment 0x%X outside pow2 512..64k", fileAlign));
            if (!IsPow2(sectAlign) || sectAlign < fileAlign)
                align.Note(V::Warn, F("SectionAlignment 0x%X not pow2 / smaller than FileAlignment", sectAlign));
            else if (sectAlign < 4096)
                align.Note(V::Warn, F("SectionAlignment 0x%X sub-page — unusual for native", sectAlign));
            if (align.detail.empty())
                align.Note(V::Ok, F("file 0x%X section 0x%X", fileAlign, sectAlign));
            align.Emit(rep.findings, "align");

            // Image size sanity.
            if (sizeOfImage == 0 || sizeOfImage < sizeOfHeaders)
                imgsz.Note(V::Fail, F("SizeOfImage 0x%X (headers 0x%X)", sizeOfImage, sizeOfHeaders));
            else if (sizeOfImage > kMaxImageSize)
                imgsz.Note(V::Fail, F("SizeOfImage 0x%X over sane cap", sizeOfImage));
            else
                imgsz.Note(V::Ok, F("SizeOfImage 0x%X, headers 0x%X", sizeOfImage, sizeOfHeaders));
            imgsz.Emit(rep.findings, "imgsize");

            if (numRva != kNumDataDirs)
                fmt.Note(V::Warn, F("NumberOfRvaAndSizes %u (16 expected)", numRva));

            // ---- sections ----------------------------------------------------------------
            if (numSections == 0 || numSections > kMaxSections)
            {
                rep.findings.push_back({ "sechead", V::Fail,
                    F("section count %u out of range", numSections) });
                return;
            }
            const size_t sectTbl = size_t(lfanew) + 0x18 + sizeOfOpt;
            const uint8_t* srow = nullptr;
            if (!c.Bytes(sectTbl, size_t(numSections) * 40, &srow))
            {
                rep.findings.push_back({ "sechead", V::Fail,
                    "section table extends past end of file" });
                return;
            }
            if (sizeOfHeaders < sectTbl + size_t(numSections) * sizeof(IMAGE_SECTION_HEADER) ||
                sizeOfHeaders > size)
            {
                rep.findings.push_back({ "sechead", V::Fail,
                    "SizeOfHeaders must contain the section table and fit in the file" });
                return;
            }

            std::vector<Section> secs;
            secs.reserve(numSections);
            uint64_t maxMapEnd = 0;
            for (uint32_t i = 0; i < numSections; ++i)
            {
                const uint8_t* r = srow + i * 40;
                Section s;
                s.name    = SecName(r);
                uint32_t vSize = 0;
                std::memcpy(&vSize, r + 8, 4);
                s.vSize = vSize;
                std::memcpy(&s.va, r + 12, 4);
                std::memcpy(&s.rawSize, r + 16, 4);
                std::memcpy(&s.raw, r + 20, 4);
                std::memcpy(&s.chars, r + 36, 4);
                uint32_t eff = s.vSize ? s.vSize : s.rawSize;
                s.mapEnd = uint64_t(s.va) + RoundUpU64(eff, sectAlign);
                secs.push_back(s);

                maxMapEnd = std::max(maxMapEnd, s.mapEnd);
                if (s.mapEnd > sizeOfImage)
                    ssec.Note(V::Fail, F("%s extent 0x%llX beyond SizeOfImage 0x%X",
                                         s.name.c_str(), (unsigned long long)s.mapEnd, sizeOfImage));
                if (eff != 0 && s.va < sizeOfHeaders)
                    ssec.Note(V::Fail, F("%s virtual span overlaps the headers", s.name.c_str()));
                if (s.rawSize != 0 && uint64_t(s.raw) + s.rawSize > size)
                    shdr.Note(V::Fail, F("%s raw 0x%X+0x%X past EOF",
                                         s.name.c_str(), s.raw, s.rawSize));
                if (s.rawSize != 0 && s.raw < sizeOfHeaders)
                    shdr.Note(V::Fail, F("%s raw data overlaps the headers", s.name.c_str()));
                if (IsPow2(sectAlign) && (s.va % sectAlign) != 0 && (s.va % 0x1000) != 0)
                    ssec.Note(V::Warn, F("%s VA 0x%X not SectionAlignment-aligned",
                                         s.name.c_str(), s.va));
            }

            // Overlap + order audit (sorted-VA layout required by loaders).
            for (uint32_t i = 0; i < numSections; ++i)
                for (uint32_t j = i + 1; j < numSections; ++j)
                {
                    const Section& a = secs[i];
                    const Section& b = secs[j];
                    if (a.rawSize && b.rawSize &&
                        uint64_t(a.raw) < uint64_t(b.raw) + b.rawSize &&
                        uint64_t(b.raw) < uint64_t(a.raw) + a.rawSize)
                        shdr.Note(V::Fail, F("%s and %s overlap in file data",
                                             a.name.c_str(), b.name.c_str()));
                    if (a.vSize == 0 && a.rawSize == 0) continue;
                    if (b.vSize == 0 && b.rawSize == 0) continue;
                    uint64_t aLo = std::min<uint64_t>(a.va, b.va);
                    uint64_t aHi = (aLo == a.va) ? a.mapEnd : b.mapEnd;
                    uint64_t bLo = (aLo == a.va) ? b.va : a.va;
                    if (aLo == bLo || aHi > bLo)
                        ssec.Note(V::Fail, F("%s and %s overlap in mapped VA space",
                                             a.name.c_str(), b.name.c_str()));
                }
            for (uint32_t i = 1; i < numSections; ++i)
                if (secs[i].va < secs[i - 1].va)
                    shdr.Note(V::Warn, "section VirtualAddress sequence decreasing (non-loader order)");

            if (maxMapEnd < uint64_t(sizeOfImage))
            {
                uint64_t rounded = RoundUpU64(maxMapEnd, sectAlign);
                if (rounded != sizeOfImage)
                    ssec.Note(V::Warn, F("sections end 0x%llX but SizeOfImage 0x%X (trailing space %s)",
                                         (unsigned long long)maxMapEnd, sizeOfImage,
                                         rounded == sizeOfImage ? "equals rounding" : "larger than rounding"));
            }
            if (ssec.detail.empty())
                ssec.Note(V::Ok, F("%u sections, all VA spans inside SizeOfImage", numSections));
            ssec.Emit(rep.findings, "sections");
            if (shdr.detail.empty())
                shdr.Note(V::Ok, "section table ordered, raw spans within file");
            shdr.Emit(rep.findings, "sechead");
            if (rep.HasFail())
                return;

            // ---- entry point ---------------------------------------------------------------
            if (epRva == 0)
            {
                ep.Note(V::Fail, "AddressOfEntryPoint 0 — nothing to invoke");
            }
            else if (epRva >= sizeOfImage)
            {
                ep.Note(V::Fail, F("entry 0x%X beyond image", epRva));
            }
            else
            {
                const Section* epSec = nullptr;
                for (const Section& s : secs)
                {
                    uint64_t lo = s.va, hi = s.va + RoundUpU64(s.vSize ? s.vSize : s.rawSize, sectAlign);
                    if (epRva >= lo && epRva < hi)
                    {
                        epSec = &s;
                        break;
                    }
                }
                if (!epSec)
                    ep.Note(V::Warn, F("entry 0x%X lies outside any section extent", epRva));
                else if ((epSec->chars & IMAGE_SCN_MEM_EXECUTE) == 0)
                    ep.Note(V::Warn, F("entry in %s which is not MEM_EXECUTABLE", epSec->name.c_str()));
                else
                    ep.Note(V::Ok, F("entry 0x%X in %s", epRva, epSec->name.c_str()));

                size_t epRaw = RvaToRaw(secs, sizeOfHeaders, epRva, 16);
                if (epRaw == kNoRaw)
                    ep.Note(V::Warn, "entry bytes not file-resident (virtual-only section)");
                else
                {
                    const uint8_t* eb = nullptr;
                    if (!c.Bytes(epRaw, 16, &eb))
                        ep.Note(V::Warn, "entry bytes truncated at EOF");
                    else
                    {
                        char hex[49];
                        for (int i = 0; i < 16; ++i)
                            _snprintf_s(hex + i * 3, 4, _TRUNCATE, "%02X ", eb[i]);
                        ep.Note(V::Ok, F("%s bytes: %s", ClassifyEpPrologue(eb, 16).c_str(), hex));
                    }
                }
            }
            ep.Emit(rep.findings, "epshape");

            // ---- data directories ----------------------------------------------------------
            uint32_t dirRva[10] = {}, dirSize[10] = {};
            for (uint32_t i = 0; i < 10; ++i)
                ReadDir(c, dirBase, numRva, i, &dirRva[i], &dirSize[i]);
            for (uint32_t i = 0; i < 10; ++i)
                if (i != DirSecurity &&
                    ((dirRva[i] == 0) != (dirSize[i] == 0) ||
                     uint64_t(dirRva[i]) + dirSize[i] > sizeOfImage))
                {
                    rep.findings.push_back({ "dirs", V::Fail,
                        F("directory %u has an invalid RVA/size span", i) });
                    return;
                }

            // Relocations — hard requirement: a manually mapped image is
            // placed at a runtime base the linker never knew.
            if (dirSize[DirReloc] == 0 || dirRva[DirReloc] == 0)
            {
                reloc.Note(V::Fail, "no base relocation directory — cannot map at runtime base");
            }
            else
            {
                size_t rRaw = RvaToRaw(secs, sizeOfHeaders, dirRva[DirReloc], dirSize[DirReloc]);
                if (rRaw == kNoRaw)
                    reloc.Note(V::Fail, F("reloc dir RVA 0x%X not file-resident", dirRva[DirReloc]));
                else
                {
                    const size_t end = size_t(dirSize[DirReloc]);
                    size_t pos = rRaw;
                    uint32_t chunks = 0, entries = 0, highlow = 0, targets = 0, badTargets = 0, pad = 0;
                    bool typeWarned = false;
                    std::vector<uint16_t> unknownTypes;
                    while (pos + 8 <= rRaw + end)
                    {
                        uint32_t pageRva = 0, blockSize = 0;
                        c.U32(pos, &pageRva);
                        c.U32(pos + 4, &blockSize);
                        if (blockSize < 8 || blockSize > (rRaw + end - pos) || (blockSize - 8) % 2 != 0)
                        {
                            reloc.Note(V::Fail, F("reloc chunk %u: bad block size 0x%X at dir+0x%X",
                                                  chunks, blockSize, uint32_t(pos - rRaw)));
                            blockSize = 0;
                            break; // verdict final; stop walking
                        }
                        if (chunks >= kMaxRelocChunks)
                        {
                            reloc.Note(V::Fail, F("reloc chunk cap exceeded at %u", chunks));
                            break;
                        }
                        if (pageRva >= sizeOfImage)
                        {
                            reloc.Note(V::Fail, F("reloc chunk page 0x%X beyond image", pageRva));
                            break;
                        }
                        uint32_t cnt = (blockSize - 8) / 2;
                        if (uint64_t(entries) + pad + cnt > kMaxDirectoryEntries)
                        {
                            reloc.Note(V::Fail, "relocation entry count exceeds the audit cap");
                            break;
                        }
                        for (uint32_t j = 0; j < cnt; ++j)
                        {
                            uint16_t e = 0;
                            c.U16(pos + 8 + j * 2, &e);
                            uint32_t t = e >> 12;
                            if (t == 0) { ++pad; continue; }
                            ++entries;
                            const uint64_t target = uint64_t(pageRva) + (e & 0xFFFu);
                            const size_t width = t == IMAGE_REL_BASED_DIR64 ? 8 :
                                                 t == IMAGE_REL_BASED_HIGHLOW ? 4 : 1;
                            if (target + width > sizeOfImage ||
                                RvaToRaw(secs, sizeOfHeaders, uint32_t(target), width) == kNoRaw)
                                ++badTargets;
                            if (t == 10) ++highlow;
                            else if (!typeWarned)
                            {
                                if (std::find(unknownTypes.begin(), unknownTypes.end(), uint16_t(t)) == unknownTypes.end())
                                    unknownTypes.push_back(uint16_t(t));
                                typeWarned = true;
                            }
                        }
                        if (cnt != 0)
                            ++targets;
                        pos += blockSize;
                        ++chunks;
                    }
                    if (pos < rRaw + end && pos + 8 > rRaw + end)
                        reloc.Note(V::Fail, "trailing <8 bytes after last reloc chunk");

                    rep.relocChunkCount   = chunks;
                    rep.relocEntryCount   = entries;
                    rep.relocDir64Count   = highlow;
                    if (badTargets != 0)
                        reloc.Note(V::Fail, F("%u reloc targets outside initialized image spans", badTargets));
                    else if (!unknownTypes.empty())
                        reloc.Note(V::Warn, F("reloc fixup types other than DIR64 present (e.g. type %u;"
                                              " supported types are HIGHLOW (3) and DIR64 (10))",
                                              (unsigned)unknownTypes.front()));
                    else if (chunks == 0)
                        reloc.Note(V::Fail, "reloc dir present but zero chunks");

                    // Coverage reportage: which sections get fixups, which do not.
                    if (reloc.verdict != V::Fail)
                    {
                        // Track section coverage flags while re-walking chunk
                        // headers (page ranges, not fixup targets).
                        std::vector<bool> covered(numSections, false);
                        for (size_t p2 = rRaw; p2 + 8 <= rRaw + end; )
                        {
                            uint32_t pageRva = 0, blockSize = 0;
                            c.U32(p2, &pageRva);
                            c.U32(p2 + 4, &blockSize);
                            if (blockSize < 8 || blockSize > (rRaw + end - p2))
                                break;
                            for (uint32_t si = 0; si < numSections; ++si)
                            {
                                const Section& s = secs[si];
                                uint64_t lo = s.va,
                                         hi = s.va + RoundUpU64(s.vSize ? s.vSize : s.rawSize, sectAlign);
                                if (uint64_t(pageRva) < hi && lo < uint64_t(pageRva) + blockSize)
                                    covered[si] = true;
                            }
                            p2 += blockSize;
                        }
                        std::string touched, untouched;
                        for (uint32_t si = 0; si < numSections; ++si)
                            if (covered[si])
                                touched += (touched.empty() ? "" : " ") + secs[si].name;
                        for (uint32_t si = 0; si < numSections; ++si)
                            if (!covered[si])
                                untouched += (untouched.empty() ? "" : " ") + secs[si].name;
                        reloc.Note(V::Ok, F("chunks %u entries %u (dir64 %u, pad %u) cover: %s%s%s",
                                            chunks, entries, highlow, pad,
                                            touched.c_str(),
                                            untouched.empty() ? "" : " | untouched: ",
                                            untouched.c_str()));
                    }
                    (void)targets;
                }
            }
            reloc.Emit(rep.findings, "relocs");

            // Exceptions (.pdata, x64 unwind tables).
            if (dirSize[DirException] == 0 || dirRva[DirException] == 0)
                exdir.Note(V::Warn, "no exception directory (driver runs without unwind tables)");
            else if (dirSize[DirException] % 12 != 0)
                exdir.Note(V::Fail, F(".pdata size 0x%X not a RUNTIME_FUNCTION multiple", dirSize[DirException]));
            else
            {
                size_t pRaw = RvaToRaw(secs, sizeOfHeaders, dirRva[DirException], dirSize[DirException]);
                if (pRaw == kNoRaw)
                    exdir.Note(V::Fail, ".pdata span is not file-resident");
                else if (dirSize[DirException] / 12 > kMaxDirectoryEntries)
                    exdir.Note(V::Fail, ".pdata entry count exceeds the audit cap");
                else
                {
                    uint32_t count = dirSize[DirException] / 12;
                    uint32_t oob = 0, unsorted = 0;
                    uint32_t prevBegin = 0;
                    rep.runtimeFunctionCount = count;
                    for (uint32_t i = 0; i < count; ++i)
                    {
                        uint32_t beg = 0, en = 0, unw = 0;
                        c.U32(pRaw + i * 12, &beg);
                        c.U32(pRaw + i * 12 + 4, &en);
                        c.U32(pRaw + i * 12 + 8, &unw);
                        if (beg >= en || en > sizeOfImage || unw >= sizeOfImage)
                            ++oob;
                        if (beg < prevBegin)
                            ++unsorted;
                        prevBegin = beg;
                    }
                    if (oob != 0)
                        exdir.Note(V::Fail, F("%u/%u RUNTIME_FUNCTIONs out of bounds", oob, count));
                    else if (unsorted != 0)
                        exdir.Note(V::Warn, F("%u .pdata ordering violations (lookup misses)", unsorted));
                    else
                        exdir.Note(V::Ok, F("%u RUNTIME_FUNCTIONs in bounds", count));
                }
            }
            exdir.Emit(rep.findings, "exdir");

            // TLS.
            if (dirSize[DirTls] == 0 || dirRva[DirTls] == 0)
                tls.Note(V::Ok, "none");
            else if (dirSize[DirTls] < 0x28)
                tls.Note(V::Fail, F("TLS dir size 0x%X < 0x28", dirSize[DirTls]));
            else
            {
                size_t tRaw = RvaToRaw(secs, sizeOfHeaders, dirRva[DirTls], dirSize[DirTls]);
                if (tRaw == kNoRaw)
                    tls.Note(V::Fail, "TLS directory span is not file-resident");
                else
                {
                    uint64_t cbVa = 0;
                    c.U64(tRaw + 24, &cbVa); // AddressOfCallBacks
                    if (cbVa == 0)
                        tls.Note(V::Ok, "TLS dir present, no callbacks");
                    else if (cbVa < imageBase || cbVa - imageBase >= sizeOfImage)
                        tls.Note(V::Fail, F("callback array 0x%llX outside image",
                                            (unsigned long long)cbVa));
                    else
                    {
                        size_t cbRaw = RvaToRaw(secs, sizeOfHeaders, uint32_t(cbVa - imageBase), 8);
                        if (cbRaw == kNoRaw)
                            tls.Note(V::Fail, F("callback array 0x%llX not file-resident",
                                                (unsigned long long)cbVa));
                        else
                        {
                            uint32_t cb = 0;
                            bool beyond = false;
                            bool terminated = false;
                            for (uint32_t i = 0; i < kMaxTlsCallbacks; ++i)
                            {
                                uint64_t fn = 0;
                                const uint64_t itemRva = cbVa - imageBase + uint64_t(i) * 8;
                                const size_t itemRaw = itemRva + 8 <= sizeOfImage
                                    ? RvaToRaw(secs, sizeOfHeaders, uint32_t(itemRva), 8) : kNoRaw;
                                if (itemRaw == kNoRaw || !c.U64(itemRaw, &fn))
                                    break;
                                if (fn == 0)
                                {
                                    terminated = true;
                                    break;
                                }
                                ++cb;
                                if (fn < imageBase || fn - imageBase >= sizeOfImage)
                                    beyond = true;
                            }
                            rep.tlsCallbackCount = cb;
                            if (!terminated)
                                tls.Note(V::Fail, "TLS callback array is truncated or exceeds the audit cap");
                            else if (beyond)
                                tls.Note(V::Fail, F("%u TLS callbacks, at least one outside image", cb));
                            else
                                tls.Note(V::Ok, F("%u TLS callbacks", cb));
                        }
                    }
                }
            }
            tls.Emit(rep.findings, "tls");

            // Debug directory (reportage + identity for later stages).
            {
                uint32_t count = dirSize[DirDebug] / 28;
                size_t dRaw = RvaToRaw(secs, sizeOfHeaders, dirRva[DirDebug], dirSize[DirDebug]);
                if (dirSize[DirDebug] % 28 != 0)
                    dbg.Note(V::Fail, F("debug dir size 0x%X not entry multiple", dirSize[DirDebug]));
                if (dirRva[DirDebug] != 0 && dRaw == kNoRaw)
                    dbg.Note(V::Fail, "debug directory span is not file-resident");
                if (count > kMaxDirectoryEntries)
                    dbg.Note(V::Fail, "debug entry count exceeds the audit cap");
                if (dirRva[DirDebug] != 0 && dRaw != kNoRaw && count != 0 && dbg.verdict != V::Fail)
                {
                    for (uint32_t i = 0; i < count; ++i)
                    {
                        uint32_t type = 0, dataSize = 0, ptr = 0;
                        c.U32(dRaw + i * 28 + 12, &type);
                        c.U32(dRaw + i * 28 + 16, &dataSize);
                        c.U32(dRaw + i * 28 + offsetof(IMAGE_DEBUG_DIRECTORY, PointerToRawData), &ptr);
                        if (type != IMAGE_DEBUG_TYPE_CODEVIEW) continue;
                        const uint8_t* rs = nullptr;
                        if (dataSize < 24 || !c.Bytes(ptr, dataSize, &rs))
                        {
                            dbg.Note(V::Fail, "CodeView payload is truncated");
                            continue;
                        }
                        if (std::memcmp(rs, "RSDS", 4) != 0)
                            continue;
                        const uint8_t* nb = rs + 24;
                        const size_t nameCap = std::min<size_t>(dataSize - 24, kMaxPdbNameBytes);
                        const size_t nameLength = strnlen(reinterpret_cast<const char*>(nb), nameCap);
                        if (nameLength == nameCap)
                        {
                            dbg.Note(V::Warn, "PDB path is unterminated or exceeds the audit cap");
                            continue;
                        }
                        rep.pdbName.assign(reinterpret_cast<const char*>(nb),
                                           nameLength);
                        dbg.Note(V::Ok, F("RSDS pdb '%s'", rep.pdbName.c_str()));
                        break;
                    }
                }
                if (dbg.detail.empty())
                    dbg.Note(V::Ok, dirRva[DirDebug] ? F("%u debug entries, no RSDS", count) : "none");
            }
            dbg.Emit(rep.findings, "dbginfo");

            // Security directory: its VA field is a FILE offset.
            if (dirRva[DirSecurity] || dirSize[DirSecurity])
            {
                if (uint64_t(dirRva[DirSecurity]) + dirSize[DirSecurity] > size)
                    icert.Note(V::Warn, "certificate span past EOF");
                else
                    icert.Note(V::Ok, F("certificate at 0x%X size 0x%X", dirRva[DirSecurity], dirSize[DirSecurity]));
            }
            else
                icert.Note(V::Warn, "unsigned (no certificate directory)");
            icert.Emit(rep.findings, "cert");

            // Imports / resources presence (stage-4 inputs, reportage only).
            if (dirSize[DirImport] == 0 || dirRva[DirImport] == 0)
                iimp.Note(V::Warn, "no import directory — stage 4 is a no-op for this image");
            else
                iimp.Note(V::Ok, F("imports 0x%X bytes at RVA 0x%X", dirSize[DirImport], dirRva[DirImport]));
            iimp.Emit(rep.findings, "imports");

            // Checksum (reportage: file-integrity indicator; manual mapping
            // does not enforce it).
            {
                size_t skip = size_t(lfanew) + 0x58;   // opt+0x40 = CheckSum
                rep.checksumHeader = checksumHdr;
                if ((skip & 1) == 0)
                {
                    rep.checksumComputed = PeChecksum(data, size, skip);
                    if (checksumHdr != rep.checksumComputed)
                        chkSum.Note(V::Warn, F("header 0x%08X != computed 0x%08X", checksumHdr, rep.checksumComputed));
                    else
                        chkSum.Note(V::Ok, F("0x%08X", checksumHdr));
                }
                else
                    chkSum.Note(V::Warn, "CheckSum field not word-aligned — skipped");
            }
            chkSum.Emit(rep.findings, "checksum");

            // Exports / resources — presence facts only.
            if (dirRva[DirExport] || dirSize[DirExport])
            {
                rep.findings.push_back({ "exports", V::Ok,
                    F("exports 0x%X bytes at RVA 0x%X", dirSize[DirExport], dirRva[DirExport]) });
            }
            if (dirRva[DirResource] || dirSize[DirResource])
            {
                rep.findings.push_back({ "resources", V::Ok,
                    F("resources 0x%X bytes", dirSize[DirResource]) });
            }

            fmt.Note(V::Ok, F("machine 0x%04X, stamp 0x%08X, pdb '%s'",
                              machine, timeStamp, rep.pdbName.empty() ? "<none>" : rep.pdbName.c_str()));
            fmt.Emit(rep.findings, "format");
        }
    }

    void ImageValidator::Run(ImageReport& rep, const uint8_t* data, size_t size)
    {
        RunAudit(rep, data, size);
    }

    ImageReport ImageValidator::ValidateFile(const std::wstring& path)
    {
        ImageReport rep;
        for (wchar_t ch : path)
            rep.path.push_back((ch >= 0x20 && ch < 0x7F) ? char(ch) : '?');

        std::error_code ec;
        auto fsz = std::filesystem::file_size(path, ec);
        if (ec)
        {
            rep.findings.push_back({ "file", V::Fail, F("stat failed: %s", ec.message().c_str()) });
            return rep;
        }
        if (fsz == 0)
        {
            rep.findings.push_back({ "file", V::Fail, "empty file" });
            return rep;
        }
        if (fsz > kMaxFileBytes)
        {
            rep.findings.push_back({ "file", V::Fail,
                F("file %llu bytes over cap", (unsigned long long)fsz) });
            return rep;
        }

        std::vector<uint8_t> buf;
        buf.resize(size_t(fsz));
        std::ifstream f(path, std::ios::binary);
        if (!f || !f.read(reinterpret_cast<char*>(buf.data()), std::streamsize(buf.size())))
        {
            rep.findings.push_back({ "file", V::Fail, "read failed" });
            return rep;
        }
        rep.fileSize = fsz;
        Run(rep, buf.data(), buf.size());
        return rep;
    }

    ImageReport ImageValidator::ValidateBytes(const uint8_t* data, size_t size)
    {
        ImageReport rep;
        if (!data)
        {
            rep.findings.push_back({ "file", V::Fail, "null image buffer" });
            return rep;
        }
        if (size > kMaxFileBytes)
        {
            rep.findings.push_back({ "file", V::Fail, "buffer over cap" });
            return rep;
        }
        rep.fileSize = size;
        Run(rep, data, size);
        return rep;
    }

} // namespace dl
