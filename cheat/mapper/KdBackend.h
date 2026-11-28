#ifndef __DL_KD_BACKEND_H__
#define __DL_KD_BACKEND_H__

#include "Definitions.h"

#include <cstdint>
#include <string>

namespace dl
{
    class KdBackend
    {
    public:
        KdBackend( ) = default;
        ~KdBackend( );

        KdBackend( const KdBackend& ) = delete;
        KdBackend& operator=( const KdBackend& ) = delete;

        bool Open( const std::string& sysPath, std::string& error );
        void Close( );

        bool IsOpen( ) const { return device_ != nullptr; }

        bool MemCopy( uint64_t destination, uint64_t source, uint64_t size );
        bool SetMemory( uint64_t address, uint32_t value, uint64_t size );
        bool GetPhysicalAddress( uint64_t address, uint64_t& outPhysical );
        uint64_t MapIoSpace( uint64_t physicalAddress, uint32_t size );
        bool UnmapIoSpace( uint64_t address, uint32_t size );

        bool ReadMemory( uint64_t address, void* buffer, uint64_t size );
        bool WriteMemory( uint64_t address, const void* buffer, uint64_t size );
        bool WriteToReadOnlyMemory( uint64_t address, const void* buffer, uint32_t size );

        uint64_t NtoskrnlBase( ) const { return ntoskrnlBase_; }

        uint64_t GetKernelModuleExport( uint64_t moduleBase, const std::string& functionName );

        bool CallKernelFunction( long* outResult,
                                 uint64_t kernelFunction,
                                 uint64_t a1 = 0,
                                 uint64_t a2 = 0 );

        uint64_t AllocatePool( uint32_t poolType, uint64_t size );
        bool FreePool( uint64_t address );

        void ( *log )( const char* line, void* ctx ) = nullptr;
        void* logCtx = nullptr;

    private:
        void Log( const char* line );

        void* device_ = nullptr;
        uint64_t ntoskrnlBase_ = 0;
        std::string serviceName_;
        std::string stagedPath_;
        bool ownedService_ = false;
    };
}

#endif
