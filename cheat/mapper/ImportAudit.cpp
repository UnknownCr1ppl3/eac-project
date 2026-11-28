// ImportAudit.cpp — MapperEngine stage [4a] implementation.
//
// Hostile-input contract: no read without a bounds check, no walk without a
// hard cap. Worst case is an !ok with a message — never a fault.

#include "ImportAudit.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <cstring>

namespace dl
{
    namespace
    {
        // Sanity caps (a real .sys has a handful of dlls and symbols).
        constexpr uint32_t kMaxDescriptors = 4096;
        constexpr uint32_t kMaxItems       = 65536;
        constexpr size_t   kMaxNameBytes   = 512;   // dll / symbol name cap
        constexpr size_t   kDescriptorSize = 20;    // IMAGE_IMPORT_DESCRIPTOR

        struct Sec
        {
            uint32_t va = 0;
            uint32_t vSize = 0;
            uint32_t raw = 0;
            uint32_t rawSize = 0;
        };

        // Layout mirror — same section rules as stage [1] and stage [3].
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
            // belongs to the SECTION table that follows the directory, not to
            // this offset (the classic double-count bug the fixture caught).
            dirBase       = uint32_t(ntOff + sizeof(uint32_t) + sizeof(IMAGE_FILE_HEADER)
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
            if (sizeOfHeaders < tabOff + size_t(n) * sizeof(IMAGE_SECTION_HEADER) || sizeOfHeaders > bytes)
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
                if ((s.rawSize && s.raw < sizeOfHeaders) || uint64_t(s.raw) + s.rawSize > bytes ||
                    (extent && s.va < sizeOfHeaders) ||
                    uint64_t(s.va) + extent > sizeOfImage)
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
            return true;
        }

        size_t kNoRaw = size_t(-1);

        // Same semantics as the [1]/[3] mirrors.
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

        // NUL-terminated C string inside the mapped image. Scans byte by byte
        // through the section mapping (a name must not need to be contiguous
        // in raw bytes unless it stays inside one section — both are handled).
        // Fails on unresident bytes, on overrun, or on no NUL within cap.
        bool ReadCStr(const uint8_t* image, size_t bytes,
                      const std::vector<Sec>& secs, uint32_t sizeOfHeaders,
                      uint32_t rva, size_t cap, std::string& out)
        {
            out.clear();
            for (size_t i = 0; i <= cap; ++i)
            {
                const uint64_t cur = uint64_t(rva) + i;
                const size_t raw = RvaToRaw(secs, sizeOfHeaders, uint32_t(cur), 1);
                if (raw == kNoRaw || raw >= bytes)
                    return false;   // ran out of resident image bytes before a NUL
                const uint8_t ch = image[raw];
                if (ch == 0)
                    return i != 0 || cap != 0; // an immediate NUL is a valid empty name
                if (i == cap)
                    return false;   // no NUL within cap
                out.push_back(char(ch));
            }
            return false;
        }
    }

    ImportAuditResult ImportAudit::Run(const uint8_t* image, size_t bytes)
    {
        ImportAuditResult out;

        uint32_t sizeOfHeaders = 0, sizeOfImage = 0, numRva = 0, dirBase = 0;
        std::vector<Sec> secs;
        if (!CollectLayout(image, bytes, sizeOfHeaders, sizeOfImage, numRva, dirBase, secs))
        {
            out.ok = false;
            out.firstError = "image layout unusable (stages [1]/[3] should have rejected this)";
            return out;
        }

        // Import directory (index 1). Absent = clean no-op (nothing to resolve;
        // the validator already reports "stage 4 is a no-op" for this image).
        if (numRva <= 1 /* IMAGE_DIRECTORY_ENTRY_IMPORT */)
            return out;
        uint32_t dirRva = 0, dirSize = 0;
        memcpy(&dirRva, image + dirBase + 1 * 8, 4);
        memcpy(&dirSize, image + dirBase + 1 * 8 + 4, 4);
        if (dirRva == 0 && dirSize == 0)
            return out;
        if (dirRva == 0 || dirSize == 0)
        {
            out.ok = false;
            out.firstError = "import directory has an invalid RVA/size pair";
            return out;
        }

        const size_t dirRaw = RvaToRaw(secs, sizeOfHeaders, dirRva, dirSize);
        if (dirRaw == kNoRaw || dirRaw + dirSize > bytes)
        {
            out.ok = false;
            out.firstError = "import directory is not file-resident";
            return out;
        }

        size_t off = dirRaw;
        const size_t dirEnd = dirRaw + dirSize;
        while (true)
        {
            if (off + kDescriptorSize > dirEnd || off + kDescriptorSize > bytes)
            {
                out.ok = false;
                out.firstError = "import directory truncated before the all-zero terminator";
                return out;
            }
            if (out.descriptorCount >= kMaxDescriptors)
            {
                out.ok = false;
                out.firstError = "import descriptor cap exceeded";
                return out;
            }

            IMAGE_IMPORT_DESCRIPTOR d{};
            memcpy(&d, image + off, sizeof(d));
            // Terminator is the ALL-FIELDS-ZERO descriptor. OriginalFirstThunk
            // alone may legitimately be 0 (bound-import layout carries live
            // Name/FirstThunk with an empty INT), so testing only the union's
            // Characteristics would misread that as the end of the table.
            if (d.Characteristics == 0 && d.TimeDateStamp == 0 && d.ForwarderChain == 0 &&
                d.Name == 0 && d.FirstThunk == 0)
                break;
            ++out.descriptorCount;

            // DLL name.
            if (d.Name == 0 || d.Name >= sizeOfImage)
            {
                out.ok = false;
                out.firstError = "import descriptor has an invalid Name RVA";
                return out;
            }
            std::string dll;
            if (!ReadCStr(image, bytes, secs, sizeOfHeaders, d.Name, kMaxNameBytes, dll) || dll.empty())
            {
                out.ok = false;
                out.firstError = "import descriptor DLL name is unresident, unterminated, or empty";
                return out;
            }

            // Thunk arrays. The name source is the INT when present, else the
            // IAT (bound-import layout). The patch target is ALWAYS FirstThunk.
            if (d.FirstThunk == 0 || d.FirstThunk >= sizeOfImage)
            {
                out.ok = false;
                out.firstError = "import descriptor has no IAT thunk base (FirstThunk)";
                return out;
            }
            const uint64_t thunkBase = d.FirstThunk;
            const uint64_t nameSrc = d.OriginalFirstThunk ? uint64_t(d.OriginalFirstThunk)
                                                          : thunkBase;
            if (nameSrc >= sizeOfImage)
            {
                out.ok = false;
                out.firstError = "thunk array RVA outside the image";
                return out;
            }

            for (uint64_t j = 0; ; ++j)
            {
                if (out.items.size() >= kMaxItems)
                {
                    out.ok = false;
                    out.firstError = "import item cap exceeded";
                    return out;
                }
                const uint64_t entryRva = nameSrc + j * 8;
                if (entryRva + 8 > sizeOfImage)
                {
                    out.ok = false;
                    out.firstError = "thunk array unterminated (runs past the image)";
                    return out;
                }
                const size_t thunkRaw = RvaToRaw(secs, sizeOfHeaders,
                                                 uint32_t(entryRva), 8);
                if (thunkRaw == kNoRaw || thunkRaw + 8 > bytes)
                {
                    out.ok = false;
                    out.firstError = "thunk array is not file-resident";
                    return out;
                }
                uint64_t thunk = 0;
                memcpy(&thunk, image + thunkRaw, 8);
                if (thunk == 0)
                    break;    // terminator: descriptor done

                ImportItem item;
                item.dll = dll;
                if (thunk & IMAGE_ORDINAL_FLAG64)
                {
                    item.byOrdinal = true;
                    item.ordinal = uint16_t(thunk);
                    ++out.ordinalCount;
                }
                else
                {
                    // IMPORT_BY_NAME { u16 hint; char name[]; }
                    const uint32_t nameRva = uint32_t(thunk & 0xFFFFFFFFull);
                    if (nameRva + 2 > sizeOfImage)
                    {
                        out.ok = false;
                        out.firstError = "named import RVA outside the image";
                        return out;
                    }
                    const size_t hintRaw = RvaToRaw(secs, sizeOfHeaders, nameRva, 2);
                    if (hintRaw == kNoRaw)
                    {
                        out.ok = false;
                        out.firstError = "IMPORT_BY_NAME span is not file-resident";
                        return out;
                    }
                    std::string name;
                    if (!ReadCStr(image, bytes, secs, sizeOfHeaders,
                                  nameRva + 2, kMaxNameBytes, name) || name.empty())
                    {
                        out.ok = false;
                        out.firstError = "import function name is unresident, unterminated, or empty";
                        return out;
                    }
                    item.function = name;
                    ++out.namedCount;
                }

                // The [4b] patch target: base + slot*8 must be a whole slot.
                const uint64_t slotRva = thunkBase + j * 8;
                if (slotRva + 8 > sizeOfImage)
                {
                    out.ok = false;
                    out.firstError = "IAT slot RVA outside the image (thunk arrays differ in length)";
                    return out;
                }
                item.thunkRva = uint32_t(slotRva);
                out.items.push_back(item);
            }

            off += kDescriptorSize;
        }

        return out;
    }

} // namespace dl
