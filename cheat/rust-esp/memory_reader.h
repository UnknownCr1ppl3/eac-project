#pragma once
// g_driver for rust_sdk.h: reads Rust game memory through the hypervisor's
// identity mapping (all of physical memory mapped into this process at
// pIdentity+phys). Zero kernel transitions per read.
#include <Windows.h>
#include <cstdint>
#include <cstring>

#include <SharedCheatLibrary\memory.hpp>

class RustReader {
private:
    IdentityMapping* _map = nullptr;

public:
    void Init(PVOID pIdentity, unsigned long long* pGameCr3) {
        _map = new IdentityMapping(pIdentity, pGameCr3);
    }
    bool Ready() const { return _map != nullptr; }

    // raw: translate guest VA -> PA via the game's page tables, then read
    // through the identity view, page by page
    bool read_memory(void* pVa, void* pOut, std::size_t sz) {
        if (!_map || !pVa || !pOut || !sz)
            return false;
        std::uintptr_t va = (std::uintptr_t)pVa;
        std::uint8_t* dst = (std::uint8_t*)pOut;
        while (sz) {
            std::uintptr_t pa = _map->VirtToPhy(va);
            if (!pa)
                return false;
            void* p = _map->PhyToVirt(pa);
            if (!p)
                return false;
            std::size_t chunk = 0x1000 - (va & 0xfff);
            if (chunk > sz)
                chunk = sz;
            __try {
                memcpy(dst, p, chunk);
            }
            __except (EXCEPTION_EXECUTE_HANDLER) {
                return false;
            }
            dst += chunk;
            va += chunk;
            sz -= chunk;
        }
        return true;
    }

    template <typename T>
    T read(std::uintptr_t va) {
        T out{};
        read_memory((void*)va, &out, sizeof(T));
        return out;
    }
};

extern RustReader* g_driver;
