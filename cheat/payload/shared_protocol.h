#pragma once
// ---------------------------------------------------------------------------
// Devo payload <-> usermode shared-section protocol.
//
// One 4MB section, name fixed. Runner creates it BEFORE mapping the payload
// (so the config is readable at payload entry); the payload opens it by name
// from kernel (OBJ_KERNEL_HANDLE) and maps a view; the ESP opens the same
// name afterwards. The payload's kernel handle keeps the object + name alive
// after the runner exits.
//
// Layout (offsets from section start):
//   0x0000  DevoConfig    (runner writes, payload reads)
//   0x0400  DevoStatus    (payload writes, usermode reads)
//   0x0800  DevoBatch     (reqs + results; seq/done handshake)
//
// Includable from kernel C and usermode C/C++: no OS headers here.
// ---------------------------------------------------------------------------

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DEVO_SECTION_SIZE      0x400000u   // 4 MB
#define DEVO_SECTION_NAME_W    L"Global\\{9ac1e8b2-52b1-4a2f-8e1e-11c87ff820d3}"

#define DEVO_OFF_CONFIG   0x0000u
#define DEVO_OFF_STATUS   0x0400u
#define DEVO_OFF_BATCH    0x0800u

#define DEVO_MAGIC_CONFIG 0x434F5644u   // "DVOC"
#define DEVO_MAGIC_STATUS 0x53565644u   // "DVVS"

// ---- ops (DevoReq.op) ----
#define DEVO_OP_PING   0u
#define DEVO_OP_READ   2u
#define DEVO_OP_SCAN   1u
#define DEVO_OP_SCRUB  3u

// ---- req->status (payload writes back) ----
#define DEVO_REQ_PENDING 0u
#define DEVO_REQ_OK      1u
#define DEVO_REQ_BADTRAN 2u   // translation failed (unmapped VA)
#define DEVO_REQ_BADREAD 3u   // physical read failed
#define DEVO_REQ_BADRANGE 4u  // dstOffset/size outside section

// ---- cfg->runnerFlags ----
#define DEVO_RUNFL_SCRUB_NOW  0x1u

// ---- status->scanState ----
#define DEVO_SCAN_IDLE     0u
#define DEVO_SCAN_RUNNING  1u
#define DEVO_SCAN_READY    2u
#define DEVO_SCAN_FAILED   3u

// ---- status->scanError ----
#define DEVO_SCANERR_NONE          0u
#define DEVO_SCANERR_NORANGES      1u
#define DEVO_SCANERR_NOTFOUND      2u   // image name not present in physmem
#define DEVO_SCANERR_NOVALIDPAIR   3u   // EPROCESS found, no DTB/base validated
#define DEVO_SCANERR_READFAIL      4u

// ---- status->scrubState ----
#define DEVO_SCRUB_PENDING   0u
#define DEVO_SCRUB_DONE      1u
#define DEVO_SCRUB_FAILED    2u
#define DEVO_SCRUB_NOTARGETS 3u   // no nonempty scrubNames
#define DEVO_SCRUB_NOOFFSETS 4u   // nt RVAs for the tables not available

typedef struct _DevoConfig {
    uint32_t magic;                 // DEVO_MAGIC_CONFIG
    uint32_t pollUs;                // kernel poll interval, microseconds (100..10000)
    wchar_t  gameImageName[24];     // e.g. L"rust_client.exe" (ASCII name in wide form)
    char     scrubNames[4][24];     // staged driver basenames; empty entries skipped
    uint32_t runnerFlags;           // DEVO_RUNFL_*
    uint32_t reserved[8];
} DevoConfig;                        // fits in 0x400

typedef struct _DevoStatus {
    uint32_t magic;                 // DEVO_MAGIC_STATUS (payload sets)
    volatile uint32_t scanState;
    uint32_t scanError;
    uint32_t scrubState;
    uint32_t scrubMask;             // bit0: MmUnloadedDrivers cleaned, bit1: PiDDB cleaned
    uint32_t buildNumber;
    uint32_t pad0;
    volatile uint64_t gameCr3;      // real DTB of the game (physical, unpoisoned)
    uint64_t gameBase;              // game image base (VA)
    uint64_t eprocessPa;            // EPROCESS physical address
    uint64_t imageKernelBase;       // where the mapper placed the image
    uint64_t imagePoolBase;         // where the payload relocated itself
    uint64_t threadCid;             // debug
    uint64_t reserved[4];
} DevoStatus;                        // fits in 0x400

#define DEVO_MAX_REQS 512u

typedef struct _DevoReq {
    volatile uint32_t op;           // in: DEVO_OP_*
    volatile uint32_t status;       // out: DEVO_REQ_*
    uint32_t size;                  // in: byte count
    uint32_t flags;                 // in: reserved
    uint64_t va;                    // in: source VA in game address space
    uint64_t dstOffset;             // in: offset from section start for the result
} DevoReq;                          // 32 bytes

typedef struct _DevoBatch {
    volatile uint32_t seq;          // user increments to submit
    volatile uint32_t done;         // payload sets == seq when complete
    volatile uint32_t lastStatus;   // DEVO_REQ_OK if all reqs ok, else first failure
    uint32_t count;                 // in: number of reqs (<= DEVO_MAX_REQS)
    uint32_t reserved[3];
    DevoReq reqs[DEVO_MAX_REQS];    // at batch + 0x20
} DevoBatch;                         // 0x20 + 512*32 = 0x4020

// results area begins right after DevoBatch: DEVO_OFF_BATCH + sizeof(DevoBatch)
#define DEVO_OFF_RESULTS  (DEVO_OFF_BATCH + 0x4020u)
#define DEVO_RESULTS_SIZE (DEVO_SECTION_SIZE - DEVO_OFF_RESULTS)

#ifdef __cplusplus
} // extern "C"
#endif
