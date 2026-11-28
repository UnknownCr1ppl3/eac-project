#ifndef __DL_AMD_MAP_H__
#define __DL_AMD_MAP_H__

#include "Definitions.h"
#include "AmdBackend.h"

#include <cstdint>
#include <string>
#include <vector>

namespace dl
{
    struct AmdMapConfig
    {
        std::vector<uint8_t> subjectImage;
        std::string backendSysPath;
        std::string donorInfPath;
        bool freeAfterEntry = true;

        void ( *log )( const char* line, void* ctx ) = nullptr;
        void* logCtx = nullptr;
    };

    struct AmdMapResult
    {
        bool mapped = false;
        bool entered = false;
        long entryStatus = 0;
        uint64_t imageBase = 0;
        bool freed = false;
        std::string error;

        // Trace-scrub inputs: the staged image name (random dl*.sys) that
        // MmUnloadedDrivers / PiDDBCacheTable rows will carry, plus the
        // service name for registry-side checks. Filled by RunAmdMap.
        std::string stagedDriverName;
        std::string serviceName;
    };

    AmdMapResult RunAmdMap( AmdMapConfig& cfg );
}

#endif
