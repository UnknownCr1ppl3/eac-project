#ifndef __DL_SERVICE_UTILS_H__
#define __DL_SERVICE_UTILS_H__

#include "Definitions.h"

// SCM leg: registers the backend driver, loads it, and does the hygiene-side
// of load so no artifacts linger past the run. Behavior notes:
//   - Service name is randomized per session unless the caller pins it
//     (kRandomPrefix + entropy mix).
//   - "Fail loudly" policy: if Defender's ASR blocks the .sys write, we report
//     it and stop. Nothing here disables or sidesteps any protection.

namespace dl
{
    class ServiceUtils
    {
    public:
        // Random per-session service name, e.g. "qkwl7f3d72"; kRandomPrefix
        // keeps it recognizable during debugging without being a stable
        // identifier ("no traces" policy: name varies each run).
        static std::string RandomName();

        // Copy .sys to target path (default: the same dir as the hosting exe,
        // under the service name)                       (returned actual path).
        static bool StageBinary(const std::string& sysSource,
                                const std::string& serviceName,
                                std::string& outPath);

        static bool Create(const std::string& name, const std::string& sysPath);
        static bool Start(const std::string& name);
        static bool Stop(const std::string& name);
        static bool Delete(const std::string& name);
        static bool Exists(const std::string& name);

        // One-shot: stage binary if needed, create, start. Returns the device
        // path on success: \\.\ServiceName
        static bool BringUp(const std::string& sysSource,
                            const std::string& name,
                            std::string& devicePathOut,
                            std::string& stagedPathOut);

        // Hygiene: stop, delete, and (best-effort) remove the staged file.
        static bool TearDown(const std::string& name,
                             const std::string& stagedPath,
                             bool deleteFile = true);
    };

} // namespace dl

#endif // __DL_SERVICE_UTILS_H__
