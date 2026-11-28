#pragma once
// Devo payload internals. Kernel-mode only.

#include <ntddk.h>
#include <initguid.h>
#include "shared_protocol.h"

#if defined(__cplusplus)
extern "C" {
#endif

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t  i32;
typedef int64_t  i64;

// ---- global state (lives in the relocated pool image) ----
typedef struct _DevoState {
    u8*      imageBase;        // pool-relocated image base
    u64      imageSize;
    HANDLE   sectionHandle;    // kernel handle, keeps the section alive
    u8*      sectionView;      // mapped view (System-process VA)
    u64      sectionViewSize;

    // game identity
    u64      gameCr3;
    u64      gameBase;
    u64      eprocessPa;

    // physical memory ranges (pool copy)
    u64*     rangeStarts;
    u64*     rangeEnds;        // exclusive
    u32      rangeCount;
    u64      maxPhysAddr;

    // mapped-window cache (page tables + data pages)
    // small LRU-ish cache; single kernel thread => no locks
    struct {
        u64   pa;              // window base physical
        u8*   va;              // mapped kernel VA
    } win[32];
    u32      winNext;

    u32      buildNumber;
    u8       scanDone;
    u8       scrubPending;
    u8       scrubDone;
    u64      imageKernelBase;   // where the mapper placed the image
    u64      threadCid;
} DevoState;

extern DevoState g_devo;

// ---- util.c ----
void*  dv_memcpy(void* dst, const void* src, u64 n);
void*  dv_memset(void* dst, int v, u64 n);
int    dv_memcmp(const void* a, const void* b, u64 n);
void*  dv_memmove(void* dst, const void* src, u64 n);
u64    dv_ascii_len(const char* s, u64 cap);
int    dv_ieq_ascii(const char* a, const char* b, u64 cap);
u64    dv_wto_ascii(const wchar_t* w, char* out, u64 cap);
int    dv_ieq_ascii_wide(const wchar_t* w, const char* ascii, u64 asciiCap);

// ---- ntkrn.c ----
u8*    nt_base(void);                      // ntoskrnl base VA (NULL until init)
u32    nt_build(void);
void*  nt_routine(const wchar_t* name);    // MmGetSystemRoutineAddress
int    nt_init(void);                      // base + build; 0 ok
int    nt_fallback_scrub_rvas(void);       // signature fallback for RVA table

// Offline-derived RVAs for this exact kernel build (ntkrn.c owns the table).
// Filled after IDA pass; 0 = unavailable (scrub reports NOOFFSETS).
typedef struct _NtRvaTable {
    u32 mmUnloadedDrivers;
    u32 mmLastUnloadedDriver;
    u32 piDdbCacheTable;
    u32 piDdbCacheTableLock;
} NtRvaTable;
extern NtRvaTable g_ntRva;

// ---- physmem.c ----
int    phys_ranges_init(void);             // MmGetPhysicalMemoryRanges snapshot
u8*    phys_map(u64 pa, u64 len);          // MmMapIoSpace window (cache-aware)
void   phys_unmap_all(void);
int    phys_read(u64 pa, void* out, u32 len);      // returns 0 ok
int    phys_read_u64(u64 pa, u64* out);
int    phys_read_u32(u64 pa, u32* out);
int    phys_read_u16(u64 pa, u16* out);
int    phys_read_u8(u64 pa, u8* out);
// scan all RAM windows for an 8-byte pattern at 8-byte stride; calls cb(hitPa)
typedef int (*dv_scan_cb)(u64 hitPa, void* ctx);
int    phys_scan_u64(u64 pattern, dv_scan_cb cb, void* ctx);

// ---- cr3.c ----
int    cr3_recover(const char* asciiName); // 0 ok; fills g_devo game fields

// ---- reader.c ----
int    rd_translate(u64 cr3, u64 va, u64* paOut);   // 0 ok
int    rd_read_va(u64 va, void* out, u32 len);      // uses g_devo.gameCr3
void   rd_process_batch(void);                     // consumes DevoBatch

// ---- scrub.c ----
void   scrub_run(void);

// ---- comms.c ----
int    comms_init(void);                   // open + map shared section
void   comms_thread(void* ctx);            // payload main loop
void   comms_fail(u32 scanError);          // park + report

#if defined(__cplusplus)
} // extern "C"
#endif
