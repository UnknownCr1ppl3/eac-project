#include "KdMap.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <psapi.h>

#include <cstring>

namespace dl
{
    namespace
    {
        struct RelocBlock
        {
            uint64_t address;
            uint16_t* item;
            uint32_t count;
        };

        struct ImportFunction
        {
            std::string name;
            uint64_t* address;
        };

        struct ImportModule
        {
            std::string moduleName;
            std::vector<ImportFunction> functions;
        };

        void CollectRelocs( void* image, std::vector<RelocBlock>& out )
        {
            const auto nt = ( IMAGE_NT_HEADERS64* ) ( ( uint8_t* ) image +
                ( ( IMAGE_DOS_HEADER* ) image )->e_lfanew );

            const uint32_t dirRva = nt->OptionalHeader
                .DataDirectory[ IMAGE_DIRECTORY_ENTRY_BASERELOC ].VirtualAddress;
            const uint32_t dirSize = nt->OptionalHeader
                .DataDirectory[ IMAGE_DIRECTORY_ENTRY_BASERELOC ].Size;

            if ( !dirRva || !dirSize )
                return;

            auto block = ( IMAGE_BASE_RELOCATION* ) ( ( uint8_t* ) image + dirRva );
            const uint8_t* end = ( uint8_t* ) block + dirSize;

            while ( ( uint8_t* ) block < end && block->SizeOfBlock )
            {
                const uint32_t entryCount = ( block->SizeOfBlock - sizeof( IMAGE_BASE_RELOCATION ) )
                                            / sizeof( uint16_t );
                RelocBlock rb;
                rb.address = ( uint64_t ) image + block->VirtualAddress;
                rb.item = ( uint16_t* ) ( block + 1 );
                rb.count = entryCount;
                out.push_back( rb );
                block = ( IMAGE_BASE_RELOCATION* ) ( ( uint8_t* ) block + block->SizeOfBlock );
            }
        }

        void CollectImports( void* image, std::vector<ImportModule>& out )
        {
            const auto nt = ( IMAGE_NT_HEADERS64* ) ( ( uint8_t* ) image +
                ( ( IMAGE_DOS_HEADER* ) image )->e_lfanew );

            const uint32_t dirRva = nt->OptionalHeader
                .DataDirectory[ IMAGE_DIRECTORY_ENTRY_IMPORT ].VirtualAddress;

            if ( !dirRva )
                return;

            auto desc = ( IMAGE_IMPORT_DESCRIPTOR* ) ( ( uint8_t* ) image + dirRva );

            while ( desc->Name )
            {
                ImportModule mod;
                mod.moduleName = ( const char* ) ( ( uint8_t* ) image + desc->Name );

                uint64_t thunkRva = desc->OriginalFirstThunk
                    ? desc->OriginalFirstThunk : desc->FirstThunk;
                auto thunk = ( IMAGE_THUNK_DATA64* ) ( ( uint8_t* ) image + thunkRva );
                auto fixup = ( uint64_t* ) ( ( uint8_t* ) image + desc->FirstThunk );

                while ( thunk->u1.AddressOfData )
                {
                    if ( IMAGE_SNAP_BY_ORDINAL64( thunk->u1.AddressOfData ) )
                    {
                        ImportFunction fn;
                        fn.name = "#" + std::to_string( IMAGE_ORDINAL64( thunk->u1.AddressOfData ) );
                        fn.address = fixup;
                        mod.functions.push_back( fn );
                    }
                    else
                    {
                        auto byName = ( IMAGE_IMPORT_BY_NAME* ) ( ( uint8_t* ) image +
                            ( uint32_t ) thunk->u1.AddressOfData );
                        ImportFunction fn;
                        fn.name = ( const char* ) byName->Name;
                        fn.address = fixup;
                        mod.functions.push_back( fn );
                    }

                    ++thunk;
                    ++fixup;
                }

                out.push_back( std::move( mod ) );
                ++desc;
            }
        }

        uint64_t FindKernelModule( const std::string& wantNameLower )
        {
            LPVOID modules[ 1024 ] = { };
            DWORD needed = 0;
            if ( !::EnumDeviceDrivers( modules, sizeof( modules ), &needed ) )
                return 0;

            const int count = ( int ) ( needed / sizeof( LPVOID ) );
            for ( int i = 0; i < count; ++i )
            {
                char name[ 128 ] = { };
                if ( ::GetDeviceDriverBaseNameA( modules[ i ], name, sizeof( name ) ) )
                {
                    std::string lower = name;
                    for ( auto& c : lower )
                        c = ( char ) tolower( ( unsigned char ) c );
                    if ( lower == wantNameLower )
                        return ( uint64_t ) modules[ i ];
                }
            }
            return 0;
        }

        bool FixSecurityCookie( void* image, uint64_t kernelBase )
        {
            const auto nt = ( IMAGE_NT_HEADERS64* ) ( ( uint8_t* ) image +
                ( ( IMAGE_DOS_HEADER* ) image )->e_lfanew );

            const uint32_t dirRva = nt->OptionalHeader
                .DataDirectory[ IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG ].VirtualAddress;
            if ( !dirRva )
                return true;

            auto config = ( IMAGE_LOAD_CONFIG_DIRECTORY* ) ( ( uint8_t* ) image + dirRva );
            if ( !config->SecurityCookie )
                return true;

            uint64_t cookie = config->SecurityCookie - ( uint64_t ) kernelBase
                            + ( uint64_t ) image;
            auto cookiePtr = ( uint64_t* ) cookie;

            if ( *cookiePtr != 0x2B992DDFA232 )
                return true;

            uint64_t fresh = 0x2B992DDFA232 ^ ::GetCurrentProcessId( ) ^ ::GetCurrentThreadId( );
            if ( fresh == 0x2B992DDFA232 )
                fresh = 0x2B992DDFA233;

            *cookiePtr = fresh;
            return true;
        }
    }

    KdMapResult RunKdMap( KdMapConfig& cfg )
    {
        KdMapResult result;

        auto fail = [ &result ]( std::string message )
        {
            result.error = std::move( message );
            return result;
        };

        if ( cfg.subjectImage.empty( ) )
            return fail( "empty subject image" );

        const auto data = cfg.subjectImage.data( );

        const auto nt = ( IMAGE_NT_HEADERS64* ) ( data +
            ( ( IMAGE_DOS_HEADER* ) data )->e_lfanew );

        if ( ( ( IMAGE_DOS_HEADER* ) data )->e_magic != IMAGE_DOS_SIGNATURE ||
             nt->Signature != IMAGE_NT_SIGNATURE )
            return fail( "invalid PE image" );

        if ( nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC )
            return fail( "image is not 64 bit" );

        KdBackend backend;
        backend.log = cfg.log;
        backend.logCtx = cfg.logCtx;

        std::string openError;
        if ( !backend.Open( cfg.backendSysPath, openError ) )
            return fail( openError );

        uint32_t imageSize = nt->OptionalHeader.SizeOfImage;

        void* local = ::VirtualAlloc( nullptr, imageSize,
                                      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE );
        if ( !local )
            return fail( "cannot allocate the local staging image" );

        DWORD headerSize = IMAGE_FIRST_SECTION( nt )->VirtualAddress;
        if ( cfg.destroyHeader )
            imageSize -= headerSize;

        uint64_t kernelBase = backend.AllocatePool( 0, imageSize );
        if ( !kernelBase )
        {
            ::VirtualFree( local, 0, MEM_RELEASE );
            return fail( "kernel pool allocation failed" );
        }

        const uint64_t realBase = kernelBase;
        bool ok = true;

        do
        {
            memcpy( local, data, nt->OptionalHeader.SizeOfHeaders );

            const auto section = IMAGE_FIRST_SECTION( nt );
            for ( int i = 0; i < nt->FileHeader.NumberOfSections; ++i )
            {
                if ( section[ i ].Characteristics & IMAGE_SCN_CNT_UNINITIALIZED_DATA )
                    continue;

                memcpy( ( uint8_t* ) local + section[ i ].VirtualAddress,
                        data + section[ i ].PointerToRawData,
                        section[ i ].SizeOfRawData );
            }

            if ( cfg.destroyHeader )
                kernelBase -= headerSize;

            std::vector<RelocBlock> relocs;
            CollectRelocs( local, relocs );

            const int64_t delta = ( int64_t ) ( kernelBase - nt->OptionalHeader.ImageBase );
            for ( const auto& block : relocs )
            {
                for ( uint32_t i = 0; i < block.count; ++i )
                {
                    const uint16_t type = block.item[ i ] >> 12;
                    const uint16_t offset = block.item[ i ] & 0xFFF;

                    if ( type == IMAGE_REL_BASED_DIR64 )
                        * ( uint64_t* ) ( block.address + offset ) += delta;
                }
            }

            if ( !FixSecurityCookie( local, kernelBase ) )
            {
                ok = false;
                result.error = "security cookie fix failed";
                break;
            }

            std::vector<ImportModule> imports;
            CollectImports( local, imports );

            for ( const auto& mod : imports )
            {
                std::string lower = mod.moduleName;
                for ( auto& c : lower )
                    c = ( char ) tolower( ( unsigned char ) c );

                uint64_t moduleBase = FindKernelModule( lower );
                if ( !moduleBase )
                    moduleBase = backend.NtoskrnlBase( );

                for ( const auto& fn : mod.functions )
                {
                    uint64_t addr = 0;
                    if ( fn.name[ 0 ] == '#' )
                    {
                        ok = false;
                        result.error = "ordinal imports are not supported: " + mod.moduleName;
                        break;
                    }

                    addr = backend.GetKernelModuleExport( moduleBase, fn.name );
                    if ( !addr && moduleBase != backend.NtoskrnlBase( ) )
                        addr = backend.GetKernelModuleExport( backend.NtoskrnlBase( ), fn.name );

                    if ( !addr )
                    {
                        ok = false;
                        result.error = "unresolved import " + fn.name + " (" + mod.moduleName + ")";
                        break;
                    }

                    *fn.address = addr;
                }

                if ( !ok )
                    break;
            }

            if ( !ok )
                break;

            if ( !backend.WriteMemory( realBase,
                                       ( uint8_t* ) local + ( cfg.destroyHeader ? headerSize : 0 ),
                                       imageSize ) )
            {
                ok = false;
                result.error = "image write to kernel failed";
                break;
            }

            result.mapped = true;
            result.imageBase = realBase;

            const uint64_t entry = kernelBase + nt->OptionalHeader.AddressOfEntryPoint;

            long status = 0;
            if ( !backend.CallKernelFunction( &status, entry,
                                              realBase,
                                              realBase ) )
            {
                ok = false;
                result.error = "DriverEntry call failed";
                break;
            }

            result.entered = true;
            result.entryStatus = status;
        }
        while ( false );

        if ( cfg.freeAfterEntry && result.entered )
        {
            result.freed = backend.FreePool( realBase );
        }
        else if ( !result.entered )
        {
            backend.FreePool( realBase );
        }

        ::VirtualFree( local, 0, MEM_RELEASE );
        backend.Close( );

        return result;
    }
}
