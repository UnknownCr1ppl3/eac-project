#include "Relocator.h"
#include <cstring>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace dl
{
    namespace
    {
        size_t kNoRaw = size_t(-1);

        // Mirror of ImageValidator's (stage-[1]) layout: headers are identity-
        // mapped in a standard PE; sections follow their own VirtualAddress /
        // PointerToRawData. Stage 3 must not be able to disagree with stage 1
        // on where an RVA's bytes actually live.
        struct Sec
        {
            uint32_t va = 0;
            uint32_t vSize = 0;
            uint32_t raw = 0;
            uint32_t rawSize = 0;
        };

        bool CollectLayout(const uint8_t* image, size_t bytes,
                           uint32_t& sizeOfHeaders, std::vector<Sec>& secs,
                           IMAGE_NT_HEADERS64* headerOut = nullptr)
        {
            sizeOfHeaders = 0;
            secs.clear();
            if (!image || bytes > 0x08000000u || bytes < sizeof(IMAGE_DOS_HEADER))
                return false;
            IMAGE_DOS_HEADER dos{};
            memcpy(&dos, image, sizeof(dos));
            if (dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew < LONG(sizeof(IMAGE_DOS_HEADER)))
                return false;
            const size_t ntOff = size_t(dos.e_lfanew);
            if (ntOff > bytes || sizeof(IMAGE_NT_HEADERS64) > bytes - ntOff)
                return false;
            IMAGE_NT_HEADERS64 nth{};
            memcpy(&nth, image + ntOff, sizeof(nth));
            if (nth.Signature != IMAGE_NT_SIGNATURE)
                return false;
            if (nth.FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
                nth.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
                return false;
            if (nth.FileHeader.SizeOfOptionalHeader != sizeof(IMAGE_OPTIONAL_HEADER64) ||
                nth.OptionalHeader.NumberOfRvaAndSizes > IMAGE_NUMBEROF_DIRECTORY_ENTRIES)
                return false;
            sizeOfHeaders = nth.OptionalHeader.SizeOfHeaders;
            if (nth.OptionalHeader.SizeOfImage == 0 || nth.OptionalHeader.SizeOfImage > 0x08000000u ||
                nth.OptionalHeader.SizeOfImage < sizeOfHeaders)
                return false;

            const uint16_t n = nth.FileHeader.NumberOfSections;
            if (n == 0 || n > 96)
                return false;
            const size_t tabOff = ntOff + sizeof(uint32_t) + sizeof(IMAGE_FILE_HEADER)
                                + nth.FileHeader.SizeOfOptionalHeader;
            if (tabOff + size_t(n) * sizeof(IMAGE_SECTION_HEADER) > bytes)
                return false;
            if (sizeOfHeaders < tabOff + size_t(n) * sizeof(IMAGE_SECTION_HEADER) || sizeOfHeaders > bytes)
                return false;
            secs.reserve(n);
            for (uint16_t i = 0; i < n; ++i)
            {
                IMAGE_SECTION_HEADER sh{};
                memcpy(&sh, image + tabOff + size_t(i) * sizeof(sh), sizeof(sh));
                Sec s{};
                s.va = sh.VirtualAddress;
                s.vSize = sh.Misc.VirtualSize;
                s.raw = sh.PointerToRawData;
                s.rawSize = sh.SizeOfRawData;
                const uint64_t extent = s.vSize ? s.vSize : s.rawSize;
                if ((s.rawSize && s.raw < sizeOfHeaders) || uint64_t(s.raw) + s.rawSize > bytes ||
                    (extent && s.va < sizeOfHeaders) ||
                    uint64_t(s.va) + extent > nth.OptionalHeader.SizeOfImage)
                    return false;
                for (const Sec& previous : secs)
                {
                    const uint64_t previousExtent = previous.vSize ? previous.vSize : previous.rawSize;
                    if ((extent && previousExtent && uint64_t(s.va) < uint64_t(previous.va) + previousExtent &&
                         uint64_t(previous.va) < uint64_t(s.va) + extent) ||
                        (s.rawSize && previous.rawSize && uint64_t(s.raw) < uint64_t(previous.raw) + previous.rawSize &&
                         uint64_t(previous.raw) < uint64_t(s.raw) + s.rawSize))
                        return false;
                }
                secs.push_back(s);
            }
            if (headerOut)
                *headerOut = nth;
            return true;
        }

        // Same semantics as the validator's RvaToRaw: kNoRaw for bytes that are
        // not materialized in the file (.bss-like virtual-only spans) — a
        // relocated pointer must live in initialized data, so those are fatal
        // fixup targets here.
        size_t RvaToRaw(const std::vector<Sec>& secs, uint32_t sizeOfHeaders,
                        uint32_t rva, size_t length = 1)
        {
            if (rva < sizeOfHeaders)
                return length <= size_t(sizeOfHeaders - rva) ? size_t(rva) : kNoRaw;
            for (const Sec& s : secs)
            {
                const uint64_t eff = s.vSize ? s.vSize : s.rawSize;
                if (rva >= s.va && uint64_t(rva) - s.va < eff)
                {
                    const uint64_t delta = uint64_t(rva) - s.va;
                    if (delta >= s.rawSize || length > s.rawSize - delta || length > eff - delta)
                        return kNoRaw;
                    return size_t(s.raw) + delta;
                }
            }
            return kNoRaw;
        }
    }

    bool Relocator::Apply(uint8_t* image, size_t bytes, uint64_t newBase, RelocStats& st)
    {
        st = RelocStats{}; // fresh stats regardless of outcome

        uint32_t sizeOfHeaders = 0;
        std::vector<Sec> secs;
        IMAGE_NT_HEADERS64 nth{};
        if (!CollectLayout(image, bytes, sizeOfHeaders, secs, &nth))
            return false;

        const uint64_t preferred = nth.OptionalHeader.ImageBase;
        // Unsigned wrap (newBase < preferred) is legitimate for reverse moves.
        const uint64_t delta = newBase ? (newBase - preferred) : 0;

        const IMAGE_DATA_DIRECTORY d = nth.OptionalHeader.NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_BASERELOC
            ? nth.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC] : IMAGE_DATA_DIRECTORY{};
        if (d.Size == 0 || d.VirtualAddress == 0)
        {
            // No relocation table: the image can only sit at its preferred
            // base. A no-move apply is a success; any move is impossible.
            return d.Size == 0 && d.VirtualAddress == 0 && delta == 0;
        }

        const size_t dirRaw = RvaToRaw(secs, sizeOfHeaders, d.VirtualAddress, d.Size);
        if (dirRaw == kNoRaw)
            return false;                       // reloc dir must be file-resident
        if (dirRaw + d.Size > bytes)
            return false;                       // directory cannot extend past EOF

        size_t off = dirRaw;
        const size_t dirEnd = dirRaw + d.Size;
        while (off + sizeof(IMAGE_BASE_RELOCATION) <= dirEnd)
        {
            IMAGE_BASE_RELOCATION block{};
            memcpy(&block, image + off, sizeof(block));
            const auto* blk = &block;
            if (blk->SizeOfBlock < sizeof(IMAGE_BASE_RELOCATION) ||
                (blk->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) % sizeof(uint16_t) != 0)
                return false;                   // structurally impossible block
            if (off + blk->SizeOfBlock > dirEnd)
                return false;                   // block overruns the directory
            ++st.blocks;
            if (st.blocks > 8192)
                return false;

            const uint32_t count = (blk->SizeOfBlock - uint32_t(sizeof(IMAGE_BASE_RELOCATION))) / uint32_t(sizeof(uint16_t));
            if (uint64_t(st.entries) + st.absolute + st.unknown + st.outOfBuf + count > 1048576)
                return false;
            for (uint32_t i = 0; i < count; ++i)
            {
                uint16_t e = 0;
                memcpy(&e, image + off + sizeof(IMAGE_BASE_RELOCATION) + size_t(i) * sizeof(e), sizeof(e));
                const uint16_t type = uint16_t(e >> 12);
                const uint64_t target = uint64_t(blk->VirtualAddress) + (e & 0xFFFu);

                if (type == IMAGE_REL_BASED_ABSOLUTE)
                {
                    ++st.absolute;
                    continue;
                }
                if (target >= nth.OptionalHeader.SizeOfImage)
                {
                    ++st.outOfBuf;
                    continue;
                }
                const uint32_t rva = uint32_t(target);
                if (type == IMAGE_REL_BASED_HIGHLOW)
                {
                    const size_t raw = RvaToRaw(secs, sizeOfHeaders, rva, 4);
                    if (raw == kNoRaw || raw + 4 > bytes)
                    {
                        ++st.outOfBuf;
                        continue;
                    }
                    ++st.highLow;
                    ++st.entries;
                    if (delta)
                    {
                        uint32_t v;
                        memcpy(&v, image + raw, 4);
                        v += uint32_t(delta);    // per PE spec: low 32 bits
                        memcpy(image + raw, &v, 4);
                    }
                }
                else if (type == IMAGE_REL_BASED_DIR64)
                {
                    const size_t raw = RvaToRaw(secs, sizeOfHeaders, rva, 8);
                    if (raw == kNoRaw || raw + 8 > bytes)
                    {
                        ++st.outOfBuf;
                        continue;
                    }
                    ++st.dir64;
                    ++st.entries;
                    if (delta)
                    {
                        uint64_t v;
                        memcpy(&v, image + raw, 8);
                        v += delta;
                        memcpy(image + raw, &v, 8);
                    }
                }
                else
                {
                    ++st.unknown;                // unsupported type: fatal below
                }
            }
            off += blk->SizeOfBlock;
        }
        return off == dirEnd && st.outOfBuf == 0 && st.unknown == 0;
    }

    bool Relocator::SelfTest(const std::vector<uint8_t>& file, uint64_t delta,
                             RelocStats& fwd, RelocStats& back,
                             size_t* firstDiffOffset, std::vector<uint8_t>* healedOut)
    {
        fwd = RelocStats{};
        back = RelocStats{};
        if (firstDiffOffset)
            *firstDiffOffset = SIZE_MAX;
        if (healedOut)
            healedOut->clear();
        if (file.size() < sizeof(IMAGE_DOS_HEADER))
            return false;

        // Preferred base from the original file: Apply never touches the NT
        // header, so the inverse pass below resolves the exact -delta.
        uint64_t preferred = 0;
        {
            uint32_t soh = 0;
            std::vector<Sec> secs;
            IMAGE_NT_HEADERS64 nth{};
            if (!CollectLayout(file.data(), file.size(), soh, secs, &nth))
                return false;
            preferred = nth.OptionalHeader.ImageBase;
        }

        std::vector<uint8_t> scratch = file;
        RelocStats a{}, b{};
        if (!Apply(scratch.data(), scratch.size(), preferred + delta, a))
            return false;
        // The heal MUST re-read the buffer's ImageBase accounting: Apply
        // computes delta against the NT header's CURRENT value, which is
        // untouched by the forward pass — so "move back to preferred" would
        // be a delta-0 no-op. Healing means moving to preferred - delta,
        // yielding exactly the inverse delta against the untouched header.
        if (!Apply(scratch.data(), scratch.size(), preferred - delta, b))
            return false;
        fwd = a;
        back = b;
        if (file.size() < 1)
            return false;
        if (scratch.size() != file.size())
            return false;
        const uint8_t* fixed = scratch.data();
        const uint8_t* orig  = file.data();
        for (size_t i = 0; i < file.size(); ++i)
        {
            if (fixed[i] != orig[i])
            {
                if (firstDiffOffset)
                    *firstDiffOffset = i;
                if (healedOut)
                    *healedOut = scratch;
                return false;
            }
        }
        if (healedOut)
            healedOut->clear();
        return true;
    }

} // namespace dl
