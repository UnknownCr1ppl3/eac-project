#ifndef __DL_ENVIRONMENT_PROBE_H__
#define __DL_ENVIRONMENT_PROBE_H__

#include "Definitions.h"
#include <string>
#include <vector>

// Usermode-only environment interrogation. Everything here runs through
// documented NtQuerySystemInformation channels - no kernel writes, no driver
// dependency - so it is safe to call before, during, and after an engine run.
//
//   SystemCodeIntegrityInformation (103)  -> CI/HVCI/VBS posture.
//   SystemModuleInformation       (11)   -> loaded kernel module table
//                                            (bases of the staged drivers and
//                                            ntoskrnl; anchor for translation).
//
// These two feed the exec leg's hard gates:
//   * HVCI ON  -> image-code phys patching is hypervisor-enforced read-only;
//                 the loader must detect it and fail loudly BEFORE any risky
//                 write, not discover it via a bugcheck.
//   * Module bases are also the only "honest" visibility into where OUR OWN
//     staged drivers landed (their RVAs are known from the disarchive decode).

namespace dl
{
    // Bit semantics verified against PHNT (SYSTEM_CODEINTEGRITY_INFORMATION,
    // class 103): the HVCI bits gate at 0x400..0x2000, NOT at 0x10/0x20 - an
    // earlier guess put them low and would have printed false "HVCI ON"
    // verdicts whenever UMCI audit/exclusion bits (0x08/0x10) were set.
    struct IntegrityState
    {
        uint32_t options = 0;    // raw CodeIntegrityOptions from the kernel
        bool vbsEnabled   = false; // 0x0200 VBS / system integrity policy enabled (hard gate)
        bool ciEnabled    = false; // 0x0001 CODEINTEGRITY_OPTION_ENABLED
        bool testsign     = false; // 0x0002 CODEINTEGRITY_OPTION_TESTSIGN
        bool umci         = false; // 0x0004 CODEINTEGRITY_OPTION_UMCI_ENABLED
        bool debugmode    = false; // 0x0080 CODEINTEGRITY_OPTION_DEBUGMODE
        bool hvciKmci     = false; // 0x0400 HVCI kernel-mode CI ENFORCED (hard gate)
        bool hvciAudit    = false; // 0x0800 HVCI KMCI audit mode (not enforced, logged)
        bool hvciStrict   = false; // 0x1000 HVCI KMCI strict mode (implies enforced)
        bool hvciIum      = false; // 0x2000 HVCI IUM (Credential Guard) active
        bool whqlEnforced = false; // 0x4000 WHQL enforcement (driver signing gate)
    };

    struct ModuleInfo
    {
        uint64_t base = 0;
        uint32_t size = 0;
        std::string path;       // full path as the loader knows it
        size_t nameOffset = 0;  // file-name offset within path
        const char* Name() const { return path.c_str() + nameOffset; }
    };

    class EnvironmentProbe
    {
    public:
        // Returns false only when the query itself fails (old build or class
        // filtered); callers treat false as "posture unknown" and must not
        // infer safety from that - the write-stickiness probe is the arbiter.
        bool QueryIntegrity(IntegrityState& out);
        bool QueryModules(std::vector<ModuleInfo>& out);
        // Alternative module-table channels for builds that redact the class-11
        // ImageBase fields even with SeLoadDriverPrivilege enabled:
        //   QueryModulesEx   - class 65 SystemModuleInformationEx (PHNT:
        //                      RTL_PROCESS_MODULE_INFORMATION_EX = class-11
        //                      entry + NextOffset). Both the contiguous-
        //                      stride layout and the linked-walk are exposed
        //                      via exStrideLinked; the caller decides which
        //                      interpretation the data supports.
        //   QueryDriverBases - PsAPI EnumDeviceDrivers (documented wrapper;
        //                      separate internal channel from the raw query).
        bool QueryModulesEx(std::vector<ModuleInfo>& out, bool& exStrideLinked,
                            std::string* diag = nullptr);
        bool QueryDriverBases(std::vector<ModuleInfo>& out,
                              std::string* diag = nullptr);
        // Case-insensitive substring match against the full module path
        // (lowercase needle). First match in load order wins.
        bool FindModuleByPath(const std::string& needleLower, ModuleInfo& out);
    };

} // namespace dl

#endif // __DL_ENVIRONMENT_PROBE_H__
