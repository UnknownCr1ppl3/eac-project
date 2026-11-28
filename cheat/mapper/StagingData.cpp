#include "StagingData.h"

#include <cstdio>
#include <cwchar>
#include <cstring>

namespace dl
{
    namespace
    {
        // DRIVER_OBJECT layout anchors the contract names. The offsets are
        // the x64 Win10/11 shape; the field VALUES matter only at entry and
        // the entry path performs zero dereferences (map subject: main.cpp
        // stores g_DriverObject and returns), so the anchors are sanity
        // rails, and any layout drift shows up as the loud structural
        // checks below instead of a silent wire break.
        inline constexpr uint32_t kDrObjSize   = 0x188;
        inline constexpr uint16_t kDrObjType   = 4;      // IO_TYPE_DRIVER
        inline constexpr uint32_t kDrObjOffsetType        = 0x00;
        inline constexpr uint32_t kDrObjOffsetSize        = 0x02;
        inline constexpr uint32_t kDrObjOffsetDeviceObject= 0x08;
        inline constexpr uint32_t kDrObjOffsetDriverStart = 0x18;
        inline constexpr uint32_t kDrObjOffsetDriverSize  = 0x20;
        inline constexpr uint32_t kDrObjOffsetDriverSection=0x28;
        inline constexpr uint32_t kDrObjOffsetDriverName  = 0x38; // UNICODE_STRING
        inline constexpr uint32_t kDrObjOffsetDriverInit  = 0x58;

        inline void Put16(std::vector<uint8_t>& b, uint32_t rva, uint16_t v)
        {
            std::memcpy(b.data() + rva, &v, sizeof(v));
        }
        inline void Put32(std::vector<uint8_t>& b, uint32_t rva, uint32_t v)
        {
            std::memcpy(b.data() + rva, &v, sizeof(v));
        }
        inline void Put64(std::vector<uint8_t>& b, uint32_t rva, uint64_t v)
        {
            std::memcpy(b.data() + rva, &v, sizeof(v));
        }
        inline void PutUStr(std::vector<uint8_t>& b, uint32_t rva,
                            uint16_t maxLenInclNul, uint32_t bufRva)
        {
            // UNICODE_STRING { Length, MaximumLength, (pad), Buffer* }.
            // Kernel convention: Length counts bytes EXCLUDING the NUL
            // terminator, MaximumLength INCLUDING it. maxLenInclNul arrives
            // as (wchars+1)*2; an empty string is {0, 2} over its NUL.
            const uint16_t lenExclNul =
                static_cast<uint16_t>(maxLenInclNul >= 2 ? maxLenInclNul - 2 : 0);
            Put16(b, rva + 0x00, lenExclNul);
            Put16(b, rva + 0x02, maxLenInclNul);
            Put32(b, rva + 0x04, 0);
            // Buffer is a kernel VA at runtime; the offline bytes zero the
            // slot and the runtime-fill list carries the rva.
            (void)bufRva;
            Put64(b, rva + 0x08, 0);
        }
        inline uint32_t AlignUp(uint32_t v, uint32_t a)
        {
            return (v + a - 1) / a * a;
        }
        inline uint16_t WideLenBytes(const std::wstring& w)
        {
            // bytes the UNICODE_STRING counts: wchars + NUL, doubled.
            return static_cast<uint16_t>((w.size() + 1) * sizeof(wchar_t));
        }
        inline void CastWide(const std::wstring& w, std::vector<uint8_t>& b,
                             uint32_t rva)
        {
            for (size_t i = 0; i < w.size(); ++i)
            {
                const uint16_t ch = static_cast<uint16_t>(w[i]);
                Put16(b, rva + uint32_t(i) * 2u, ch);
            }
            Put16(b, rva + uint32_t(w.size()) * 2u, 0);
        }
    }

    bool StagingData::MapLoadedLayout(const uint8_t* fileBytes, size_t fileLen,
                                      uint32_t sizeOfImage,
                                      std::vector<uint8_t>& out,
                                      std::string& diag)
    {
        if (fileBytes == nullptr || fileLen < 0x40 || sizeOfImage == 0)
        {
            diag = "loaded layout: truncated image";
            return false;
        }
        // DOS header: e_lfanew at +0x3C; the MZ signature is checked for
        // coherence (this pass runs after stage [1], but the byte mover
        // refuses garbage loudly instead of shipping a poisoned layout).
        if (fileBytes[0] != 0x4D || fileBytes[1] != 0x5A)
        {
            diag = "loaded layout: DOS signature absent";
            return false;
        }
        uint32_t eLfanew = 0;
        std::memcpy(&eLfanew, fileBytes + 0x3C, sizeof(eLfanew));
        if (eLfanew + 0x18 > fileLen ||
            std::memcmp(fileBytes + eLfanew, "PE\0\0", 4) != 0)
        {
            diag = "loaded layout: NT signature out of range";
            return false;
        }
        // COFF: section table begins at e_lfanew + 0x18 (optional header
        // size) and each row is 0x28; SizeOfOptionalHeader at e_lfanew+0x14.
        uint16_t optHdrSize = 0, secCount = 0;
        std::memcpy(&optHdrSize, fileBytes + eLfanew + 0x14, sizeof(optHdrSize));
        std::memcpy(&secCount, fileBytes + eLfanew + 0x06, sizeof(secCount));
        const size_t secBase = size_t(eLfanew) + 0x18 + optHdrSize;
        if (secCount == 0 || secCount > 96 ||
            secBase + size_t(secCount) * 0x28 > fileLen)
        {
            diag = "loaded layout: section table out of range";
            return false;
        }
        uint32_t sizeOfHeaders = 0;
        std::memcpy(&sizeOfHeaders, fileBytes + eLfanew + 0x18 + 0x3C,
                    sizeof(sizeOfHeaders));
        if (sizeOfHeaders == 0 || sizeOfHeaders > sizeOfImage ||
            sizeOfHeaders > fileLen)
        {
            diag = "loaded layout: header extent out of range";
            return false;
        }

        out.assign(sizeOfImage, 0);
        // headers: raw == virtual at RVA 0..sizeOfHeaders.
        std::memcpy(out.data(), fileBytes, sizeOfHeaders);

        for (uint16_t s = 0; s < secCount; ++s)
        {
            const uint8_t* row = fileBytes + secBase + size_t(s) * 0x28;
            uint32_t va = 0, vs = 0, rawSize = 0, rawPtr = 0;
            std::memcpy(&va,      row + 0x0C, sizeof(va));
            std::memcpy(&vs,      row + 0x08, sizeof(vs));
            std::memcpy(&rawPtr,  row + 0x14, sizeof(rawPtr));
            std::memcpy(&rawSize, row + 0x10, sizeof(rawSize));
            if (va == 0 && vs == 0 && rawSize == 0)
                continue; // degenerate row (the validator may have warned)
            if (vs == 0 && rawSize != 0)
            {
                // Malformed row: raw data without a virtual extent has no
                // defined landing RVA; truncating would hide the damage.
                diag = "loaded layout: section VirtualSize zero with raw data";
                return false;
            }
            const size_t copyLen = size_t(vs < rawSize ? vs : rawSize);
            // Uninitialized-only rows (rawSize 0) keep their zero fill; the
            // copied extent must land inside the in-memory span.
            if (copyLen != 0 && (uint64_t(va) + copyLen > sizeOfImage))
            {
                diag = "loaded layout: section extents overflow the image";
                return false;
            }
            if (rawSize != 0 && (uint64_t(rawPtr) + rawSize > fileLen))
            {
                diag = "loaded layout: section raw slice out of file";
                return false;
            }
            if (copyLen != 0)
                std::memcpy(out.data() + va, fileBytes + rawPtr, copyLen);
        }
        diag.clear();
        return true;
    }

    bool StagingData::Build(const std::vector<uint8_t>& imageBytes,
                            uint32_t imageActualSize, uint32_t entryRva,
                            const std::wstring& driverNameW,
                            const std::wstring& regPathW,
                            StagingContent& out, std::string& diag)
    {
        if (imageBytes.empty() || imageActualSize == 0 ||
            imageActualSize > imageBytes.size())
        {
            diag = "staging build: empty/truncated image bytes";
            return false;
        }
        if (entryRva >= imageActualSize)
        {
            diag = "staging build: entry RVA outside the image";
            return false;
        }

        // Layout positions: image first (page-granular span, zero padding
        // behind the true extent), DRIVER_OBJECT at the next 0x40 boundary
        // behind it, name/reg-path buffers behind that. pageCount is the
        // FULL staged span the layouts occupy — the engine checks the
        // caller's staging against it, the plans cover exactly these pages.
        out.imageSize = imageActualSize;
        out.entryRva  = entryRva;

        uint32_t cur = AlignUp(imageActualSize, 0x40);
        out.drObjRva = cur;
        cur += kDrObjSize;
        cur = AlignUp(cur, 0x10);
        out.drNameUStrRva = cur; cur += 0x10;
        out.drNameBufRva = cur;
        cur += static_cast<uint32_t>((driverNameW.size() + 1) * sizeof(wchar_t));
        out.regPathUStrRva = AlignUp(cur, 0x10);
        cur = out.regPathUStrRva + 0x10;
        out.regPathBufRva = cur;
        cur += static_cast<uint32_t>((regPathW.size() + 1) * sizeof(wchar_t));

        const uint32_t layoutBytes = AlignUp(cur, kStagingPage);
        out.pageCount = layoutBytes / kStagingPage;
        out.bytes.assign(layoutBytes, 0);

        // [image at 0]
        std::memcpy(out.bytes.data(), imageBytes.data(), imageActualSize);

        // DRIVER_OBJECT template at drObjRva
        {
            std::vector<uint8_t>& b = out.bytes;
            Put16(b, out.drObjRva + kDrObjOffsetType, kDrObjType);
            Put16(b, out.drObjRva + kDrObjOffsetSize, static_cast<uint16_t>(kDrObjSize));
            // DeviceObject null; DriverSection null; unload nulls.
            Put32(b, out.drObjRva + kDrObjOffsetDriverSize, imageActualSize);
            const uint16_t nameBytes = WideLenBytes(driverNameW);
            PutUStr(b, out.drObjRva + kDrObjOffsetDriverName,
                    nameBytes, out.drNameBufRva);
            PutUStr(b, out.drNameUStrRva, nameBytes, out.drNameBufRva);
            CastWide(driverNameW, b, out.drNameBufRva);
            const uint16_t regBytes = WideLenBytes(regPathW);
            PutUStr(b, out.regPathUStrRva, regBytes, out.regPathBufRva);
            CastWide(regPathW, b, out.regPathBufRva);

            out.imageSizeRva = out.drObjRva + kDrObjOffsetDriverSize;

            // Runtime-fill registry: every slot whose value is a kernel VA
            // that only exists at exec-prime time (the staged space's own
            // runtime kernel VA is the exec-prime gate's decision). The
            // layout always reserves both name and reg-path UStrs, so both
            // Buffer fills are recorded unconditionally — an empty string is
            // still a UNICODE_STRING with a valid (zero-terminator) buffer.
            out.runtimeFills.push_back(
                { out.drObjRva + kDrObjOffsetDriverStart, 8, "DriverStart (staged image kernel VA)" });
            out.runtimeFills.push_back(
                { out.drObjRva + kDrObjOffsetDriverName + 0x08, 8, "DriverName.Buffer (staged name kernel VA)" });
            out.runtimeFills.push_back(
                { out.drNameUStrRva + 0x08, 8, "DriverName shadow Buffer (same VA)" });
            out.runtimeFills.push_back(
                { out.drObjRva + kDrObjOffsetDriverInit, 8, "DriverInit (entry kernel VA)" });
            out.runtimeFills.push_back(
                { out.regPathUStrRva + 0x08, 8, "RegistryPath.Buffer (staged path kernel VA)" });
        }

        diag.clear();
        return true;
    }

    bool StagingData::CommitToViews(const StagingContent& content,
                                    const std::vector<StagingPage>& pages,
                                    std::string& diag)
    {
        if (content.bytes.empty() || pages.empty())
        {
            diag = "staging commit: no content or pages";
            return false;
        }
        if (pages.size() * kStagingPage < content.bytes.size())
        {
            diag = "staging commit: pages smaller than layout";
            return false;
        }
        for (size_t i = 0; i < pages.size(); ++i)
        {
            uint8_t* view = pages[i].view;
            if (view == nullptr)
            {
                char buf[128];
                std::snprintf(buf, sizeof(buf),
                              "staging commit: page %zu has no view "
                              "(MapViews first)", i);
                diag = buf;
                return false;
            }
            const size_t off = i * kStagingPage;
            const size_t len = (off + kStagingPage <= content.bytes.size())
                ? size_t(kStagingPage)
                : content.bytes.size() - off;
            if (len != 0)
            {
                std::memcpy(view, content.bytes.data() + off, len);
                StagingPages::FlushViewStore(view, len);
            }
        }
        diag.clear();
        return true;
    }

    bool StagingData::BuildPlans(const StagingContent& content,
                                 const std::vector<StagingPage>& pages,
                                 std::vector<StagingOp>& pushOps,
                                 std::vector<StagingOp>& verifyOps,
                                 std::string& diag)
    {
        if (content.bytes.empty() || pages.empty())
        {
            diag = "staging plans: no content or pages";
            return false;
        }
        if (pages.size() * kStagingPage < content.bytes.size())
        {
            diag = "staging plans: pages smaller than layout";
            return false;
        }
        pushOps.clear();
        verifyOps.clear();
        for (size_t p = 0; p < pages.size(); ++p)
        {
            // Legacy MapperEngine wire: op3 rows are u32-PA. This path is
            // engine-parked; refuse high pages loudly instead of wrapping.
            const uint64_t pagePa = pages[p].Pa();
            if (pagePa == 0 || pagePa + kStagingPage > 0x100000000ull)
            {
                diag = "staging plans: page PA outside the legacy u32 wire";
                return false;
            }
            const size_t off = p * kStagingPage;
            const size_t len = (off + kStagingPage <= content.bytes.size())
                ? size_t(kStagingPage)
                : content.bytes.size() - off;
            for (size_t i = 0; i < len; ++i)
            {
                const uint32_t layoutRva = static_cast<uint32_t>(off + i);
                const uint8_t value = content.bytes[layoutRva];
                StagingOp w{};
                w.kind      = StagingOpKind::Write;
                w.mode      = MemMode::Write;
                w.pa        = static_cast<uint32_t>(pagePa + i);
                w.layoutRva = layoutRva;
                w.value     = value;
                pushOps.push_back(w);

                StagingOp v{};
                v.kind      = StagingOpKind::Verify;
                v.mode      = MemMode::Read;
                v.pa        = static_cast<uint32_t>(pagePa + i);
                v.layoutRva = layoutRva;
                v.value     = value;
                verifyOps.push_back(v);
            }
        }
        diag.clear();
        return true;
    }

} // namespace dl
