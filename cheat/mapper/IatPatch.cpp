#include "IatPatch.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cstring>

namespace dl
{
    namespace
    {
        // Forwarded exports are chased through the catalog but a hop that
        // lands outside it (or a cycle) is a loud refusal, never a guess.
        constexpr uint32_t kForwardHopMax = 8;

        // Hex formatting for diagnostics — std::to_string() behind an "0x"
        // prefix reads as a wrong hexadecimal number.
        std::string Hex(uint64_t v)
        {
            char buf[19];
            std::snprintf(buf, sizeof(buf), "0x%llX",
                          static_cast<unsigned long long>(v));
            return buf;
        }

        // ==================================================================
        // The FOURTH reader of the file layout, pinned to the same section
        // rules as stages [1]/[3]/[4a] on purpose (the offline suite pins
        // the behavior agreement). Headers identity-map, then sections by
        // their own VirtualAddress / PointerToRawData; virtual-only spans
        // have no raw backing.
        // ==================================================================
        struct Sec
        {
            uint32_t va = 0;
            uint32_t vSize = 0;
            uint32_t raw = 0;
            uint32_t rawSize = 0;
        };

        const size_t kNoRaw = size_t(-1);

        bool ParseSections(const uint8_t* image, size_t bytes,
                            std::vector<Sec>& secs, uint32_t& sizeOfHeaders)
        {
            if (image == nullptr || bytes < 0x200)
                return false;
            if (image[0] != 'M' || image[1] != 'Z')
                return false;                       // no MZ
            uint32_t off = 0;
            std::memcpy(&off, image + offsetof(IMAGE_DOS_HEADER, e_lfanew), 4);
            if (off < 0x80 || off + 4 > bytes ||
                std::memcmp(image + off, "PE\0\0", 4) != 0)
                return false;                       // no PE64
            if (off + sizeof(IMAGE_NT_HEADERS64) > bytes)
                return false;
            const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(image + off);
            if (nt->FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
                nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
                return false;                       // PE32/other: outside scope
            sizeOfHeaders = nt->OptionalHeader.SizeOfHeaders;
            const uint32_t count = nt->FileHeader.NumberOfSections;
            const size_t head = off + 4 + sizeof(IMAGE_FILE_HEADER)
                              + sizeof(IMAGE_OPTIONAL_HEADER64);
            const uint32_t stride = nt->FileHeader.SizeOfOptionalHeader
                                  > sizeof(IMAGE_OPTIONAL_HEADER64)
                              ? (nt->FileHeader.SizeOfOptionalHeader
                                 - uint32_t(sizeof(IMAGE_OPTIONAL_HEADER64)))
                              : 0;
            const size_t secsOff = head + stride;
            if (secsOff + size_t(count) * sizeof(IMAGE_SECTION_HEADER) > bytes)
                return false;                       // truncated section table
            const uint64_t sizeOfImage = nt->OptionalHeader.SizeOfImage;
            for (uint32_t i = 0; i < count; ++i)
            {
                const auto* sh = reinterpret_cast<const IMAGE_SECTION_HEADER*>(
                    image + secsOff + size_t(i) * sizeof(IMAGE_SECTION_HEADER));
                Sec s;
                s.va = sh->VirtualAddress;
                s.vSize = sh->Misc.VirtualSize;
                s.raw = sh->PointerToRawData;
                s.rawSize = sh->SizeOfRawData;
                const uint32_t extent = s.vSize ? s.vSize : s.rawSize;
                if ((extent && s.va < sizeOfHeaders) ||
                    uint64_t(s.va) + extent > sizeOfImage)
                    return false;                   // header overlap / past image
                for (const Sec& previous : secs)
                {
                    const uint64_t previousExtent = previous.vSize ? previous.vSize : previous.rawSize;
                    if (((extent && previousExtent) &&
                         uint64_t(s.va) < uint64_t(previous.va) + previousExtent &&
                         uint64_t(previous.va) < uint64_t(s.va) + extent) ||
                        (s.rawSize && previous.rawSize &&
                         uint64_t(s.raw) < uint64_t(previous.raw) + previous.rawSize &&
                         uint64_t(previous.raw) < uint64_t(s.raw) + s.rawSize))
                        return false;               // overlapping spans
                }
                secs.push_back(s);
            }
            return true;
        }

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
                    if (delta >= s.rawSize || length > s.rawSize - delta ||
                        length > eff - delta)
                        return kNoRaw;
                    return size_t(s.raw) + delta;
                }
            }
            return kNoRaw;
        }

        // Audit-mirrored case folding: ASCII only — the descriptor-name
        // space is ASCII by construction.
        char Fold(char c)
        {
            return char(std::tolower(static_cast<unsigned char>(c)));
        }

        // Module-name equivalence as the kernel loader applies it (pinned by
        // the first real-image smoke run: this host's HAL.dll forwards
        // HalSetBusDataByOffset to a BARE "ntoskrnl" string): names compare
        // case-insensitively and without ".exe"/".dll" suffixes.
        std::string ModuleBase(std::string s)
        {
            for (char& c : s)
                c = Fold(c);
            for (const char* suffix : {".exe", ".dll"})
            {
                const size_t len = std::strlen(suffix);
                if (s.size() > len &&
                    s.compare(s.size() - len, len, suffix) == 0)
                    s.resize(s.size() - len);
            }
            return s;
        }
        bool NameEquals(const std::string& a, const std::string& b)
        {
            return ModuleBase(a) == ModuleBase(b);
        }

    } // namespace

    bool IatPatch::CanonicalKernelVa(uint64_t va)
    {
        return (va & 0xFFFF800000000000ull) == 0xFFFF800000000000ull;
    }

    bool IatCatalog::Add(IatCatalogEntry entry, std::string& err)
    {
        if (entry.dllName.empty())
        {
            err = "catalog entry with empty dll name";
            return false;
        }
        if (!IatPatch::CanonicalKernelVa(entry.base))
        {
            err = "catalog base for '" + entry.dllName +
                  "' is not a canonical kernel VA";
            return false;
        }
        if (!entry.table.ok)
        {
            err = "catalog table for '" + entry.dllName +
                  "' failed to load: " + entry.table.firstError;
            return false;
        }
        if (entries_.size() >= 16)
        {
            err = "catalog cap (16) reached";
            return false;
        }
        for (const IatCatalogEntry& existing : entries_)
            if (NameEquals(existing.dllName, entry.dllName))
            {
                err = "duplicate catalog dll '" + entry.dllName + "'";
                return false;
            }
        entries_.push_back(std::move(entry));
        return true;
    }

    const IatCatalogEntry* IatCatalog::Find(const std::string& dllName) const
    {
        for (const IatCatalogEntry& entry : entries_)
            if (NameEquals(entry.dllName, dllName))
                return &entry;
        return nullptr;
    }

    bool IatPatch::BuildPlan(const uint8_t* fileImage, size_t imageSize,
                             const ImportAuditResult& audit,
                             const IatCatalog& catalog,
                             IatPatchReport& out)
    {
        out = IatPatchReport{};
        if (fileImage == nullptr || imageSize < 0x200)
        {
            out.firstError = "null/short importee image";
            return false;
        }
        if (!audit.ok)
        {
            out.firstError = "stage 4a audit not ok: " + audit.firstError;
            return false;
        }
        if (catalog.Size() == 0)
        {
            out.firstError = "empty catalog (no anchors supplied)";
            return false;
        }

        std::vector<Sec> secs;
        uint32_t sizeOfHeaders = 0;
        if (!ParseSections(fileImage, imageSize, secs, sizeOfHeaders))
        {
            out.firstError = "importee image failed layout parse (audited bytes changed?)";
            return false;
        }

        // The pre-byte capture expects the audited on-disk hint values; the
        // later ApplyStaging refuses to write unless those exact bytes are
        // still there. Offsets are recorded as qwords little-endian.
        auto captureBackup = [&](const ImportItem& item, uint64_t& backup,
                                 std::string& err) -> bool
        {
            const size_t raw = RvaToRaw(secs, sizeOfHeaders, item.thunkRva, 8);
            if (raw == kNoRaw || raw + 8 > imageSize)
            {
                err = "IAT slot RVA " + Hex(item.thunkRva) +
                      " has no 8-byte raw backing";
                return false;
            }
            std::memcpy(&backup, fileImage + raw, 8);
            return true;
        };

        // Core chase: (dll, name) [by-name rows] -> catalog table -> resolve
        // -> follow forwarders by driving each hop back through the catalog.
        auto chase = [&](const std::string& startDll, bool byOrdinal,
                         uint16_t ordinal, const std::string& startName,
                         IatSlotPatch& patch, std::string& err) -> bool
        {
            const IatCatalogEntry* entry = catalog.Find(startDll);
            if (entry == nullptr)
            {
                err = "no catalog table for dll '" + startDll + "'";
                return false;
            }
            std::string dll = startDll;
            std::string fn = startName;
            for (uint32_t hop = 0; ; ++hop)
            {
                if (hop > kForwardHopMax)
                {
                    err = "forwarder chain for '" + startDll + "!" +
                          startName + "' exceeds the hop cap";
                    return false;
                }
                ResolveOutcome r = byOrdinal
                    ? ExportResolver::ResolveOrdinal(entry->table, ordinal)
                    : ExportResolver::Resolve(entry->table, fn);
                // Forwarded rows deliberately report ok == false WITH the
                // forward target recorded (see ExportCases' resolved-vs-
                // forwarded contract) — the forward check MUST come first,
                // or every forwarder looks like a resolution failure.
                if (r.forwarded)
                {
                    entry = catalog.Find(r.forwardDll);
                    if (entry == nullptr)
                    {
                        err = "forward '" + dll + "!'" +
                              (byOrdinal ? "ordinal" : fn) + "' hops into '" +
                              r.forwardDll + "' which has no catalog table";
                        return false;
                    }
                    dll = r.forwardDll;
                    fn = r.forwardFn;          // ordinal rows become name rows
                    byOrdinal = false;         // - a forward string is a name
                    ++patch.hops;
                    continue;
                }
                if (!r.ok)
                {
                    err = "resolution of '" + dll + "!'" +
                          (byOrdinal ? ("ordinal " + std::to_string(ordinal))
                                      : fn) +
                          " failed: " + r.firstError;
                    return false;
                }
                patch.targetVa = entry->base + r.rva;
                if (!IatPatch::CanonicalKernelVa(patch.targetVa))
                {
                    err = "resolved VA (rva " + Hex(r.rva) +
                          ") is not a canonical kernel VA";
                    return false;
                }
                patch.dll = dll;
                patch.function = fn;
                return true;
            }
        };

        for (const ImportItem& item : audit.items)
        {
            // Duplicate slot rows (overlaid descriptors writing one IAT
            // address twice) would make the write order changeable — refuse
            // so the patch set stays deterministically comparable.
            for (const IatSlotPatch& done : out.patches)
                if (done.thunkRva == item.thunkRva)
                {
                    out.firstError = "duplicate IAT slot RVA " +
                                     Hex(item.thunkRva) +
                                     " across import rows";
                    return false;
                }

            IatSlotPatch patch;
            patch.thunkRva = item.thunkRva;
            patch.dll = item.dll;                  // provisional; chase may correct
            patch.function = item.function;
            std::string err;
            if (!captureBackup(item, patch.expectedBackup, err))
            {
                out.firstError = err;
                return false;
            }
            if (!chase(item.dll, item.byOrdinal, item.ordinal,
                       item.function, patch, err))
            {
                out.firstError = err;
                return false;
            }
            if (item.byOrdinal)
                ++out.ordinalResolved;
            else
                ++out.namedResolved;
            if (patch.function.empty())
                patch.function = "ordinal " + std::to_string(item.ordinal);
            out.forwardChases += patch.hops;
            out.patches.push_back(std::move(patch));
        }

        out.ok = true;
        return true;
    }

    bool IatPatch::ApplyStaging(uint8_t* stagingImage, size_t stagingSize,
                                const IatPatchReport& plan,
                                std::string& err)
    {
        err.clear();
        if (stagingImage == nullptr || stagingSize < 0x200 ||
            stagingImage + stagingSize < stagingImage)
        {
            err = "null/short staging image";
            return false;
        }
        if (!plan.ok)
        {
            err = "refusing to apply a failed plan";
            return false;
        }
        std::vector<Sec> secs;
        uint32_t sizeOfHeaders = 0;
        if (!ParseSections(stagingImage, stagingSize, secs, sizeOfHeaders))
        {
            err = "staging image failed layout parse";
            return false;
        }

        for (const IatSlotPatch& patch : plan.patches)
        {
            const size_t raw = RvaToRaw(secs, sizeOfHeaders, patch.thunkRva, 8);
            if (raw == kNoRaw || raw + 8 > stagingSize)
            {
                err = "staging write at IAT slot RVA " +
                      Hex(patch.thunkRva) +
                      " has no 8-byte raw backing";
                return false;
            }
            uint64_t current = 0;
            std::memcpy(&current, stagingImage + raw, 8);
            if (current != patch.expectedBackup)
            {
                err = "stamp guard: staging slot RVA " +
                      Hex(patch.thunkRva) +
                      " holds " + Hex(current) +
                      ", expected the audited " +
                      Hex(patch.expectedBackup) +
                      " (stale layout or double apply)";
                return false;
            }
            std::memcpy(stagingImage + raw, &patch.targetVa, 8);
        }
        return true;
    }

} // namespace dl
