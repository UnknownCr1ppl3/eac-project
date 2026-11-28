#include "IoMngrBackend.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <cstring>

namespace dl
{
    static constexpr uint32_t kIoctlOpSingle   = 0x22E018u;
    static constexpr uint32_t kIoctlOpBatch    = 0x22E01Cu;

    static bool Ok(uint32_t st) { return st == 0; }

    bool IoMngrBackend::Open()
    {
        if (_h != nullptr)
            return true;
        HANDLE h = CreateFileA(R"(\\.\WTDMIoMngr)",
                               GENERIC_READ | GENERIC_WRITE,
                               0, nullptr,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h == INVALID_HANDLE_VALUE || h == nullptr)
            return false;
        _h = h;
        return true;
    }

    void IoMngrBackend::Close()
    {
        if (_h != nullptr)
        {
            CloseHandle(static_cast<HANDLE>(_h));
            _h = nullptr;
        }
    }

    BackendIoResult IoMngrBackend::RawIoctl(uint32_t code, std::vector<uint8_t> in, uint32_t outSize)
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
        {
            r.status = 0;
        }
        else
        {
            r.status = GetLastError();
            if (r.status == 0)
                r.status = 0xFFFFFFFFu;
        }
        r.out.resize(returned ? returned : r.out.size());
        return r;
    }

    bool IoMngrBackend::SendOp(OpData& op)
    {
        std::vector<uint8_t> wire(sizeof(OpData), 0);
        memcpy(wire.data(), &op, sizeof(OpData));

        auto res = RawIoctl(kIoctlOpSingle, wire, sizeof(OpData));
        if (!Ok(res.status))
            return false;

        // METHOD_BUFFERED: the driver mutated the kernel-side SystemBuffer and
        // the I/O manager copied it into our OUTPUT buffer. The input vector is
        // stale; reading results from it returns pre-call garbage (the exact
        // bug that made every probe print 0x00 while "ok").
        if (res.out.size() != sizeof(OpData))
            return false;
        memcpy(&op, res.out.data(), sizeof(OpData));
        return true;
    }

    bool IoMngrBackend::SendBatch(std::vector<OpData>& ops)
    {
        if (ops.empty() || ops.size() > 255)
            return false;

        std::vector<uint8_t> buf(sizeof(BatchHeader) + ops.size() * sizeof(OpData), 0);
        buf[0x10] = static_cast<uint8_t>(ops.size());
        memcpy(buf.data() + sizeof(BatchHeader), ops.data(), ops.size() * sizeof(OpData));

        auto res = RawIoctl(kIoctlOpBatch, buf, static_cast<uint32_t>(buf.size()));
        if (!Ok(res.status))
            return false;
        if (res.out.size() != buf.size())
            return false;

        // Same METHOD_BUFFERED rule as SendOp: results are in the output data.
        for (size_t i = 0; i < ops.size(); ++i)
            memcpy(&ops[i], res.out.data() + sizeof(BatchHeader) + i * sizeof(OpData),
                   sizeof(OpData));
        return true;
    }

    bool IoMngrBackend::PhysByte(uint32_t pa, MemMode mode, uint8_t& value, uint64_t waitUs)
    {
        OpData op{};
        op.op = 3;
        op.waitUs = waitUs;
        op.mode = static_cast<uint8_t>(mode);
        op.addr = pa;
        op.u.value = value;
        if (!SendOp(op))
            return false;
        value = op.u.value;
        return true;
    }

    bool IoMngrBackend::IoPortByte(uint16_t port, MemMode mode, uint8_t& value, uint64_t waitUs)
    {
        OpData op{};
        op.op = 2;
        op.waitUs = waitUs;
        op.mode = static_cast<uint8_t>(mode);
        op.addr = port;
        op.u.value = value;
        if (!SendOp(op))
            return false;
        value = op.u.value;
        return true;
    }

    bool IoMngrBackend::PciCfgByte(uint32_t bdfReg, PciMode mode, uint8_t& value, uint64_t waitUs)
    {
        OpData op{};
        op.op = 4;
        op.waitUs = waitUs;
        op.mode = static_cast<uint8_t>(mode);
        op.addr = bdfReg;
        op.u.value = value;
        if (!SendOp(op))
            return false;
        value = op.u.value;
        return true;
    }

    bool IoMngrBackend::Cmos(uint8_t index, MemMode mode, uint8_t& value, uint64_t waitUs)
    {
        OpData op{};
        op.op = 5;      // CMOS low bank (0x70/0x71); op 11 = high bank (0x72/0x73)
        op.waitUs = waitUs;
        op.mode = static_cast<uint8_t>(mode);
        op.idxA = index;   // index @+0x11 — op reads it there, not from addr
        op.valA = value;   // value @+0x12 in/out
        if (!SendOp(op))
            return false;
        value = op.valA;
        return true;
    }

} // namespace dl
