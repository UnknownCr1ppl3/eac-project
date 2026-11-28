#ifndef __DL_DEFINITIONS_H__
#define __DL_DEFINITIONS_H__

// Build flags
// ---------------------------------------------------------------------------
// DL_RESIDENCY_KEEP_IMAGE : defined  -> mapped image is never freed after
//                                      DriverEntry
//                           undefined -> default: match kdmapper's contract
//                                      (call entry, free image). Devo Driver's
//                                      persist machinery handles both, but the
//                                      current tested path is keep-free-mimic.
#ifndef DL_RESIDENCY_KEEP_IMAGE
#define DL_RESIDENCY_KEEP_IMAGE 0
#endif

// DL_EXEC_LEG_SYSCALL : stage-5 exec-leg selector (decision recorded at
//   selection time; the engine consumes exactly one of these paths).
//   0 (default) : driver-own trampoline — patch a stub into the backend
//                 driver's OWN rarely-used kernel code path, invoke, and
//                 restore the original bytes after each use. Contained blast
//                 radius; no live kernel code stays patched between uses.
//   1           : live-syscall patch variant. Documented fallback only — any
//                 process on the box can race it, so it stays behind this flag
//                 and is not the built path.
#ifndef DL_EXEC_LEG_SYSCALL
#define DL_EXEC_LEG_SYSCALL 0
#endif

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace dl
{
    inline constexpr uint32_t kInvalidStatus = 0xFFFFFFFFu;

    // Compile-time residency contract, evaluated by the engine once at map.
    constexpr bool kKeepImageResident = (DL_RESIDENCY_KEEP_IMAGE != 0);

    // Simple physmem copy semantics shared between all backend layers.
    enum class MemMode : uint8_t
    {
        Read = 0,   // phys -> data
        Write = 1,  // data -> phys
        Or = 2,     // phys = phys | data
        And = 3,    // phys = phys & data
        WriteAlt = 4
    };

    enum class PciMode : uint8_t
    {
        Read = 0, Write = 1, Or = 2, And = 3
    };
} // namespace dl

#endif // __DL_DEFINITIONS_H__
