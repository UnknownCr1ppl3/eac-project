#ifndef __DL_AMD_BACKEND_H__
#define __DL_AMD_BACKEND_H__

#include "Definitions.h"

#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace dl
{
    class AmdBackend
    {
    public:
        AmdBackend( ) = default;
        ~AmdBackend( );

        AmdBackend( const AmdBackend& ) = delete;
        AmdBackend& operator=( const AmdBackend& ) = delete;

        bool Open( const std::string& sysPath,
                   const std::string& donorInfPath,
                   std::string& error );
        void Close( );

        bool IsOpen( ) const { return device_ != nullptr; }

        uint32_t Version( );

        bool PhysRead( uint64_t physicalAddress, void* buffer, uint16_t length );
        bool PhysWrite( uint64_t physicalAddress, const void* buffer, uint16_t length );

        bool PhysSearch( uint64_t baseAddress,
                         uint32_t windowSize,
                         uint32_t stride,
                         const void* pattern,
                         uint16_t patternLength,
                         uint64_t& outMatchPhysical,
                         void* outBuffer,
                         uint16_t readLength );

        bool MapPhysical( uint64_t physicalAddress,
                          uint32_t length,
                          uint8_t cacheType,
                          uint64_t& outPoolCtx,
                          void*& outUserVa );
        bool UnmapPhysical( uint64_t poolCtx );

        bool AllocateContiguous( uint32_t pageCount,
                                 uint8_t cacheType,
                                 uint64_t& outPoolCtx,
                                 uint64_t& outPhysical,
                                 uint64_t& outKernelVa );
        bool FreeContiguous( uint64_t poolCtx, uint32_t pageCount );

        uint64_t NtoskrnlBase( ) const { return ntoskrnlBase_; }
        uint64_t NtoskrnlPhysical( ) const { return ntoskrnlPhys_; }

        // Trace-scrub inputs for the mapped payload (staged random name).
        const std::string& ServiceName( ) const { return serviceName_; }
        const std::string& StagedPath( ) const { return stagedPath_; }

        uint64_t GetKernelModuleExport( uint64_t moduleBase, const std::string& moduleName, const std::string& functionName );

        bool CallKernelFunction( uint64_t* outResult,
                                 uint64_t kernelFunction,
                                 uint64_t a1 = 0,
                                 uint64_t a2 = 0,
                                 uint64_t a3 = 0 );

        uint64_t AllocatePool( uint32_t poolType, uint64_t size );
        bool FreePool( uint64_t address );

        void ( *log )( const char* line, void* ctx ) = nullptr;
        void* logCtx = nullptr;

    private:
        bool BootstrapNtoskrnlPhysical( std::string& error );
        bool WriteToReadOnlyKernel( uint64_t kernelVa, const void* buffer, uint32_t size );
        uint64_t TranslateLargePage( uint64_t kernelVa );
        uint64_t FindFunctionPhysical( uint64_t kernelVa, const uint8_t* expectedBytes, uint16_t expectedLen );
        uint64_t WalkPageTables( uint64_t pml4Phys, uint64_t virtualAddress );
        uint64_t FindPml4FromAnchor( );
        uint64_t FindFunctionPhysicalByScan( uint64_t kernelVa, const uint8_t* expectedBytes, uint16_t expectedLen );
        std::vector<uint64_t> candidatePages_;
        uint64_t candidateBase_ = 0;
        bool ntoskrnlSkew_ = false;
        bool ResolveInMemoryExportRva( const char* funcName, uint64_t& rvaOut );
        std::vector<std::pair<uint64_t, uint64_t>> ramRanges_;
        bool ramRangesTried_ = false;
        bool QueryPhysicalRanges( );
        bool ForEachRamPage( const std::function<void( uint64_t )>& fn,
                             uint64_t floorAddress );

        void* device_ = nullptr;
        uint64_t ntoskrnlBase_ = 0;
        uint64_t ntoskrnlPhys_ = 0;
        uint64_t textRvaStart_ = 0;
        uint64_t textRvaEnd_ = 0;
        std::string serviceName_;
        std::string stagedPath_;
        std::string devnode_;
        bool ownedService_ = false;
    };
}

#endif
