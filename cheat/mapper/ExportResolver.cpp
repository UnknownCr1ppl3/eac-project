// ExportResolver.cpp — MapperEngine stage [4b] static-prep implementation.
//
// Hostile-input contract: no read without a bounds check, no walk without a
// hard cap. Worst case is a table with !ok and a message — never a fault.

#include "ExportResolver.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <cstddef>
#include <cstring>

namespace dl
{
    namespace
    {
        constexpr uint32_t kDirIndex     = 0;    // IMAGE_DIRECTORY_ENTRY_EXPORT
        constexpr uint32_t kMaxFunctions = 262144;   // sane kernel-image cap
        constexpr uint32_t kMaxNames     = 262144;
        constexpr size_t   kMaxNameBytes = 512;     // single export-name cap
        constexpr size_t   kMaxImageName = 128;     // export-dir Name cap
        constexpr size_t   kForwardBytes = 128;     // forward-string cap

        struct Sec
        {
            uint32_t va = 0;
            uint32_t vSize = 0;
            uint32_t raw = 0;
            uint32_t rawSize = 0;
        };

        // Layout mirror — same section rules as stages [1]/[3]/[4a].
        bool CollectLayout(const uint8_t* image, size_t bytes,
                           uint32_t& sizeOfHeaders, uint32_t& sizeOfImage,
                           uint32_t& numRva, uint32_t& dirBase,
                           std::vector<Sec>& secs)
        {
            sizeOfHeaders = 0;
            sizeOfImage = 0;
            numRva = 0;
            dirBase = 0;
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
            sizeOfImage   = nth.OptionalHeader.SizeOfImage;
            numRva        = nth.OptionalHeader.NumberOfRvaAndSizes;
            // Optional header begins right after NT sig + FileHeader; the
            // DataDirectory is at its fixed offset. SizeOfOptionalHeader
            // belongs to the section table that follows, not this offset.
            dirBase = uint32_t(ntOff + sizeof(uint32_t) + sizeof(IMAGE_FILE_HEADER)
                               + offsetof(IMAGE_OPTIONAL_HEADER64, DataDirectory));
            if (sizeOfImage == 0 || sizeOfImage > 0x08000000u || sizeOfImage < sizeOfHeaders)
                return false;

            const uint16_t n = nth.FileHeader.NumberOfSections;
            if (n == 0 || n > 96)
                return false;
            const size_t tabOff = ntOff + sizeof(uint32_t) + sizeof(IMAGE_FILE_HEADER)
                                + nth.FileHeader.SizeOfOptionalHeader;
            if (tabOff + size_t(n) * sizeof(IMAGE_SECTION_HEADER) > bytes)
                return false;
            if (sizeOfHeaders < tabOff + size_t(n) * sizeof(IMAGE_SECTION_HEADER) ||
                sizeOfHeaders > bytes)
                return false;
            secs.reserve(n);
            for (uint16_t i = 0; i < n; ++i)
            {
                IMAGE_SECTION_HEADER sh{};
                memcpy(&sh, image + tabOff + size_t(i) * sizeof(sh), sizeof(sh));
                Sec s{};
                s.va      = sh.VirtualAddress;
                s.vSize   = sh.Misc.VirtualSize;
                s.raw     = sh.PointerToRawData;
                s.rawSize = sh.SizeOfRawData;
                const uint64_t extent = s.vSize ? s.vSize : s.rawSize;
                if ((s.rawSize && s.raw < sizeOfHeaders) ||
                    uint64_t(s.raw) + s.rawSize > bytes ||
                    (extent && s.va < sizeOfHeaders) ||
                    uint64_t(s.va) + extent > sizeOfImage)
                    return false;
                for (const Sec& previous : secs)
                {
                    const uint64_t previousExtent = previous.vSize ? previous.vSize : previous.rawSize;
                    if ((extent && previousExtent &&
                         uint64_t(s.va) < uint64_t(previous.va) + previousExtent &&
                         uint64_t(previous.va) < uint64_t(s.va) + extent) ||
                        (s.rawSize && previous.rawSize &&
                         uint64_t(s.raw) < uint64_t(previous.raw) + previous.rawSize &&
                         uint64_t(previous.raw) < uint64_t(s.raw) + s.rawSize))
                        return false;
                }
                secs.push_back(s);
            }
            return true;
        }

        size_t kNoRaw = size_t(-1);

        size_t RvaToRaw(const std::vector<Sec>& secs, uint32_t sizeOfHeaders,
                        uint32_t rva, size_t length)
        {
            if (rva < sizeOfHeaders)
                return length <= size_t(sizeOfHeaders - rva) ? size_t(rva) : kNoRaw;
            for (const Sec& s : secs)
            {
                const uint64_t eff = s.vSize ? s.vSize : s.rawSize;
                if (rva >= s.va && uint64_t(rva) - s.va < eff)
                {
                    const uint64_t delta = uint64_t(rva) - s.va;
                    if (delta >= s.rawSize || length > s.rawSize - delta ||
                        length > eff - delta)
                        return kNoRaw;
                    return size_t(s.raw) + delta;
                }
            }
            return kNoRaw;
        }

        // NUL-terminated string, byte-by-byte through the section mapping.
        // An immediate NUL (empty name) parses as an EMPTY string, not an
        // error — the callers decide whether an empty name is legal.
        bool ReadCStr(const uint8_t* image, size_t bytes,
                      const std::vector<Sec>& secs, uint32_t sizeOfHeaders,
                      uint32_t rva, size_t cap, std::string& out)
        {
            out.clear();
            for (size_t i = 0; i <= cap; ++i)
            {
                if (i == cap)
                    return false;   // no NUL within cap
                const uint64_t cur = uint64_t(rva) + i;
                if (cur > 0xFFFFFFFFull)
                    return false;
                const size_t raw = RvaToRaw(secs, sizeOfHeaders, uint32_t(cur), 1);
                if (raw == kNoRaw || raw >= bytes)
                    return false;   // ran out of resident bytes before a NUL
                const uint8_t ch = image[raw];
                if (ch == 0)
                    return true;
                out.push_back(char(ch));
            }
            return false;
        }
    }

    bool ExportResolver::SplitForward(const std::string& forward,
                                      std::string& dll, std::string& fn)
    {
        dll.clear();
        fn.clear();
        const size_t dot = forward.find('.');
        if (dot == std::string::npos || dot == 0 || dot + 1 == forward.size())
            return false;
        dll = forward.substr(0, dot);
        fn  = forward.substr(dot + 1);
        return !dll.empty() && !fn.empty();
    }

    ExportTable ExportResolver::Load(const uint8_t* image, size_t bytes)
    {
        ExportTable out;

        uint32_t sizeOfHeaders = 0, sizeOfImage = 0, numRva = 0, dirBase = 0;
        std::vector<Sec> secs;
        if (!CollectLayout(image, bytes, sizeOfHeaders, sizeOfImage, numRva, dirBase, secs))
        {
            out.firstError = "image layout unusable";
            return out;
        }
        if (numRva <= kDirIndex)
        {
            out.firstError = "NumberOfRvaAndSizes excludes the export directory";
            return out;
        }

        uint32_t dirRva = 0, dirSize = 0;
        memcpy(&dirRva, image + dirBase + kDirIndex * 8, 4);
        memcpy(&dirSize, image + dirBase + kDirIndex * 8 + 4, 4);
        if (dirRva == 0 || dirSize == 0)
        {
            out.firstError = "image has no export directory";
            return out;
        }
        out.exportDirRva = dirRva;
        out.exportDirSize = dirSize;
        const size_t dirRaw = RvaToRaw(secs, sizeOfHeaders, dirRva, dirSize);
        if (dirRaw == kNoRaw || dirRaw + dirSize > bytes)
        {
            out.firstError = "export directory is not file-resident";
            return out;
        }
        if (dirSize < 40)
        {
            out.firstError = "export directory smaller than the header";
            return out;
        }

        // IMAGE_EXPORT_DIRECTORY — canonical 11-field layout (verified byte-
        // for-byte against the live host ntoskrnl.exe .edata: TimeDateStamp
        // randomized, Name@+12 pointing into the section, AddressOfFunctions
        // == dirRua + 40):
        //   +0 Characteristics u32    +4 TimeDateStamp u32
        //   +8 MajorVersion u16       +10 MinorVersion u16
        //   +12 Name u32   [1]=+16 Base   [2]=+20 NumberOfFunctions
        //   [3]=+24 NumberOfNames  [4]=+28 AddressOfFunctions
        //   [5]=+32 AddressOfNames [6]=+36 AddressOfNameOrdinals
        //   (AddressOfFunctions == dirRva + 40 in canonical images)
        uint32_t dir[7];
        for (size_t i = 0; i < 7; ++i)
            memcpy(&dir[i], image + dirRaw + 12 + i * 4, 4);
        out.imageName.clear();
        {
            std::string name;
            if (!ReadCStr(image, bytes, secs, sizeOfHeaders, dir[0], kMaxImageName, name))
            {
                out.firstError = "export-dir Name RVA is unresident or unterminated";
                return out;
            }
            out.imageName = name;   // an empty Name is recorded, then reported
        }
        out.ordinalBase   = uint16_t(dir[1] & 0xFFFF);
        out.functionCount = dir[2];
        const uint32_t nameCount = dir[3];

        if (out.functionCount == 0 || out.functionCount > kMaxFunctions)
        {
            out.firstError = "NumberOfFunctions out of range";
            return out;
        }
        if (nameCount > out.functionCount || nameCount > kMaxNames)
        {
            out.firstError = "NumberOfNames exceeds NumberOfFunctions";
            return out;
        }
        out.functionRvas.resize(out.functionCount);        for (uint32_t i = 0; i < out.functionCount; ++i)
        {
            const size_t fnRaw = RvaToRaw(secs, sizeOfHeaders,
                                          dir[4] + i * 4, 4);
            if (fnRaw == kNoRaw)
            {
                out.firstError = "EAT entry is not file-resident";
                return out;
            }
            memcpy(&out.functionRvas[i], image + fnRaw, 4);
        }
        for (uint32_t i = 0; i < nameCount; ++i)
        {
            const size_t nRaw = RvaToRaw(secs, sizeOfHeaders,
                                         dir[5] + i * 4, 4);
            const size_t oRaw = RvaToRaw(secs, sizeOfHeaders,
                                         dir[6] + i * 2, 2);
            if (nRaw == kNoRaw || oRaw == kNoRaw)
            {
                out.firstError = "name/ordinal table entry is not file-resident";
                return out;
            }
            uint32_t nameRva = 0;
            uint16_t hostIndex = 0;
            memcpy(&nameRva, image + nRaw, 4);
            memcpy(&hostIndex, image + oRaw, 2);
            if (hostIndex >= out.functionCount)
            {
                out.firstError = "name-table host index outside the EAT";
                return out;
            }

            ExportEntry e;
            if (!ReadCStr(image, bytes, secs, sizeOfHeaders, nameRva,
                          kMaxNameBytes, e.name))
            {
                out.firstError = "export name is unresident or unterminated";
                return out;
            }

            const uint32_t fnRva = out.functionRvas[hostIndex];
            if (fnRva >= dirRva && uint64_t(fnRva) - dirRva < dirSize)
            {
                // Forwarder: the EAT entry points back inside the export
                // directory, where the forward string lives.
                std::string fwd;
                if (!ReadCStr(image, bytes, secs, sizeOfHeaders, fnRva,
                              kForwardBytes, fwd) ||
                    !SplitForward(fwd, e.forwardDll, e.forwardFn))
                {
                    out.firstError = "forwarded export string malformed";
                    return out;
                }
                e.forwarded = true;
                ++out.forwarderCount;
            }
            else
            {
                e.rva = fnRva;
            }
            out.entries.push_back(std::move(e));
        }
        out.namedCount = uint32_t(out.entries.size()) - out.forwarderCount;
        out.ok = true;
        return out;
    }

    ResolveOutcome ExportResolver::Resolve(const ExportTable& table,
                                           const std::string& name)
    {
        ResolveOutcome o;
        if (!table.ok)
        {
            o.firstError = "table was not loaded";
            return o;
        }
        for (const ExportEntry& e : table.entries)
        {
            if (e.name != name)
                continue;
            if (e.forwarded)
            {
                o.forwarded = true;
                o.forwardDll = e.forwardDll;
                o.forwardFn = e.forwardFn;
                o.firstError = "forwarded to " + e.forwardDll + "." + e.forwardFn
                             + " (resolve in that image)";
                return o;
            }
            o.rva = e.rva;
            o.ok = true;
            return o;
        }
        o.firstError = "name not found among the image's named exports";
        return o;
    }

    ResolveOutcome ExportResolver::ResolveOrdinal(const ExportTable& table,
                                                  uint16_t ordinal)
    {
        ResolveOutcome o;
        if (!table.ok)
        {
            o.firstError = "table was not loaded";
            return o;
        }
        if (uint32_t(ordinal) < table.ordinalBase ||
            uint32_t(ordinal) - table.ordinalBase >= table.functionCount)
        {
            o.firstError = "ordinal out of range";
            return o;
        }
        const uint32_t rva = table.functionRvas[ordinal - table.ordinalBase];
        if (rva >= table.exportDirRva &&
            uint64_t(rva) - table.exportDirRva < table.exportDirSize)
        {
            o.firstError = "forwarded export (ordinal lookup); resolve in the "
                           "forward-target image";
            return o;
        }
        o.rva = rva;
        o.ok = true;
        return o;
    }

} // namespace dl
