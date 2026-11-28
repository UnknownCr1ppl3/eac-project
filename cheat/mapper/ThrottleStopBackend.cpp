#include "ThrottleStopBackend.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <cstring>

namespace dl
{
    static constexpr uint32_t kIoctlPhysRead   = 0x80006498u;
    static constexpr uint32_t kIoctlPhysWrite  = 0x8000649Cu;
    static constexpr uint32_t kIoctlPhysMap    = 0x8000645Cu;
    static constexpr uint32_t kIoctlPhysUnmap  = 0x80006460u;

    // Widths the driver's jump-mask (0x116) accepts for phys windows.
    static bool WidthOk(uint32_t w) { return w == 1 || w == 2 || w == 4 || w == 8; }

    // Greedy chunking: widest permitted width that still fits the remainder.
    static uint32_t SnapWidth(uint32_t rem)
    {
        if (rem >= 8) return 8;
        if (rem >= 4) return 4;
        if (rem >= 2) return 2;
        return 1;
    }

    bool ThrottleStopBackend::Open(const std::string& serviceName)
    {
        if (_h != nullptr)
            return true;
        const std::string path = R"(\\.\)" + serviceName;
        HANDLE h = CreateFileA(path.c_str(),
                               GENERIC_READ | GENERIC_WRITE,
                               0, nullptr,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h == INVALID_HANDLE_VALUE || h == nullptr)
            return false;
        _h = h;
        return true;
    }

    void ThrottleStopBackend::Close()
    {
        if (_h != nullptr)
        {
            CloseHandle(static_cast<HANDLE>(_h));
            _h = nullptr;
        }
    }

    BackendIoResult ThrottleStopBackend::RawIoctl(uint32_t code, std::vector<uint8_t> in, uint32_t outSize)
    {
        BackendIoResult r;
        if (_h == nullptr)
        {
            r.status = 0xFFFFFFFFu;
            return r;
        }
        r.out.assign(outSize ? outSize : in.size(), 0);
        uint32_t returned = 0;
        if (DeviceIoControl(static_cast<HANDLE>(_h),
                            code,
                            in.empty() ? nullptr : in.data(),
                            static_cast<uint32_t>(in.size()),
                            r.out.data(),
                            static_cast<uint32_t>(r.out.size()),
                            reinterpret_cast<LPDWORD>(&returned),
                            nullptr))
            r.status = 0;
        else
            r.status = GetLastError() ? GetLastError() : 0xFFFFFFFFu;
        r.out.resize(returned ? returned : 0);
        return r;
    }

    // ---- width-capped primitives -------------------------------------------
    //
    // READ wire  : DeviceIoControl(0x80006498, in = {u64 PA} (8 bytes EXACT),
    //              out buffer of exactly `width` bytes) -> width bytes back.
    // WRITE wire : DeviceIoControl(0x8000649C, in = {u64 PA, VALUE[width]},
    //              in-len = 8+width, out-len = 0).
    bool ThrottleStopBackend::PhysReadWidth(uint64_t pa, uint8_t* out, uint32_t width)
    {
        if (!out || !WidthOk(width) || _h == nullptr)
            return false;
        std::vector<uint8_t> in(8, 0);
        memcpy(in.data(), &pa, 8);

        std::vector<uint8_t> buf(width, 0);
        uint32_t returned = 0;
        if (!DeviceIoControl(static_cast<HANDLE>(_h), kIoctlPhysRead,
                             in.data(), 8,
                             buf.data(), width,
                             reinterpret_cast<LPDWORD>(&returned), nullptr) ||
            returned != width)
        {
            return false;
        }
        memcpy(out, buf.data(), width);
        return true;
    }

    bool ThrottleStopBackend::PhysWriteWidth(uint64_t pa, const uint8_t* inBytes, uint32_t width)
    {
        if (!inBytes || !WidthOk(width) || _h == nullptr)
            return false;
        std::vector<uint8_t> in(8 + width, 0);
        memcpy(in.data(), &pa, 8);
        memcpy(in.data() + 8, inBytes, width);

        uint32_t returned = 0;
        if (!DeviceIoControl(static_cast<HANDLE>(_h), kIoctlPhysWrite,
                             in.data(), static_cast<uint32_t>(in.size()),
                             nullptr, 0,
                             reinterpret_cast<LPDWORD>(&returned), nullptr))
        {
            return false;
        }
        return true;
    }

    // ---- bulk persistent mapping --------------------------------------------
    //
    // MAP   wire : DeviceIoControl(0x8000645C, in = {u64 PA@0, u32 LEN@8}
    //              (12 bytes EXACT), out 8 bytes) -> persistent kernel VA.
    // UNMAP wire : DeviceIoControl(0x80006460, in = {u64 VA}, out-len 0).
    bool ThrottleStopBackend::PhysMap(uint64_t pa, uint32_t len, uint64_t& kernelVaOut)
    {
        if (!len || _h == nullptr)
            return false;
        std::vector<uint8_t> in(12, 0);
        memcpy(in.data(), &pa, 8);
        memcpy(in.data() + 8, &len, 4);

        uint64_t va = 0;
        uint32_t returned = 0;
        if (!DeviceIoControl(static_cast<HANDLE>(_h), kIoctlPhysMap,
                             in.data(), 12,
                             &va, 8,                        // out-len MUST be 8 (u64 VA)
                             reinterpret_cast<LPDWORD>(&returned), nullptr) ||
            returned != 8)
        {
            return false;
        }
        kernelVaOut = va;
        return true;
    }

    bool ThrottleStopBackend::PhysUnmap(uint64_t kernelVa)
    {
        if (_h == nullptr)
            return false;
        std::vector<uint8_t> in(8, 0);
        memcpy(in.data(), &kernelVa, 8);

        uint32_t returned = 0;
        if (!DeviceIoControl(static_cast<HANDLE>(_h), kIoctlPhysUnmap,
                             in.data(), 8,
                             nullptr, 0,
                             reinterpret_cast<LPDWORD>(&returned), nullptr))
        {
            return false;
        }
        return true;
    }

    // ---- chunked interface (IPhysLeg contract) -------------------------------
    bool ThrottleStopBackend::PhysRead(uint64_t pa, uint8_t* out, uint32_t len)
    {
        if (!out || !len || _h == nullptr)
            return false;
        uint32_t off = 0;
        while (off < len)
        {
            const uint32_t w = SnapWidth(len - off);
            if (!PhysReadWidth(pa + off, out + off, w))
                return false;
            off += w;
        }
        return true;
    }

    bool ThrottleStopBackend::PhysWrite(uint64_t pa, const uint8_t* inBytes, uint32_t len)
    {
        if (!inBytes || !len || _h == nullptr)
            return false;
        uint32_t off = 0;
        while (off < len)
        {
            const uint32_t w = SnapWidth(len - off);
            if (!PhysWriteWidth(pa + off, inBytes + off, w))
                return false;
            off += w;
        }
        return true;
    }

    // IPhysLeg adapter (engine-facing).
    struct ThrottleStopLegImpl : IPhysLeg
    {
        ThrottleStopBackend* _b;
        explicit ThrottleStopLegImpl(ThrottleStopBackend* b) : _b(b) {}
        bool PhysRead(uint64_t pa, uint8_t* out, uint32_t len) override { return _b->PhysRead(pa, out, len); }
        bool PhysWrite(uint64_t pa, const uint8_t* in, uint32_t len) override { return _b->PhysWrite(pa, in, len); }
        const char* Name() const override { return "throttlestop"; }
    };

    IPhysLeg* MakeThrottleStopLeg(ThrottleStopBackend* b)
    {
        return new ThrottleStopLegImpl(b);
    }

} // namespace dl
