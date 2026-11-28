#ifndef __DL_KD_MAP_H__
#define __DL_KD_MAP_H__

#include "Definitions.h"
#include "KdBackend.h"

#include <cstdint>
#include <string>
#include <vector>

namespace dl
{
    struct KdMapConfig
    {
        std::vector<uint8_t> subjectImage;
        std::string backendSysPath;
        bool freeAfterEntry = true;
        bool destroyHeader = false;

        void ( *log )( const char* line, void* ctx ) = nullptr;
        void* logCtx = nullptr;
    };

    struct KdMapResult
    {
        bool mapped = false;
        bool entered = false;
        long entryStatus = 0;
        uint64_t imageBase = 0;
        bool freed = false;
        std::string error;
    };

    KdMapResult RunKdMap( KdMapConfig& cfg );
}

#endif
