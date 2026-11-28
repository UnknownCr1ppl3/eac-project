#include "devo.h"

// ---------------------------------------------------------------------------
// Shared-section comms + the payload main loop.
//
// The runner creates the named section before mapping; we open it by name
// with OBJ_KERNEL_HANDLE (keeps the object + name alive after the runner
// exits) and map a view into the System process. Single kernel thread,
// poll-driven, sleeping inside nt!KeDelayExecutionThread between batches
// (brief kernel residency; NMI stack walks see a legit stack while idle).
// ---------------------------------------------------------------------------

#define DEVO_KERNEL_PATH_W L"\\BaseNamedObjects\\{9ac1e8b2-52b1-4a2f-8e1e-11c87ff820d3}"

int comms_init(void)
{
    UNICODE_STRING us;
    RtlInitUnicodeString(&us, DEVO_KERNEL_PATH_W);

    OBJECT_ATTRIBUTES oa;
    InitializeObjectAttributes(&oa, &us, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE,
                               NULL, NULL);

    HANDLE h = NULL;
    NTSTATUS st = ZwOpenSection(&h, SECTION_MAP_READ | SECTION_MAP_WRITE, &oa);
    if (!NT_SUCCESS(st) || !h)
        return -1;

    PVOID base = NULL;
    SIZE_T size = DEVO_SECTION_SIZE;
    LARGE_INTEGER off;
    off.QuadPart = 0;
    st = ZwMapViewOfSection(h, (HANDLE)(LONG_PTR)-1 /* current = System */,
                            &base, 0, 0, &off, &size,
                            1 /* ViewShare */, 0, PAGE_READWRITE);
    if (!NT_SUCCESS(st) || !base)
    {
        ZwClose(h);
        return -1;
    }

    g_devo.sectionHandle = h;
    g_devo.sectionView = (u8*)base;
    g_devo.sectionViewSize = (u64)size;

    // sanity: the runner must have written the config magic before we mapped
    volatile DevoConfig* cfg = (volatile DevoConfig*)((u8*)base + DEVO_OFF_CONFIG);
    if (cfg->magic != DEVO_MAGIC_CONFIG)
    {
        ZwUnmapViewOfSection((HANDLE)(LONG_PTR)-1, base);
        ZwClose(h);
        g_devo.sectionView = NULL;
        g_devo.sectionHandle = NULL;
        return -1;
    }
    return 0;
}

static volatile DevoStatus* status_hdr(void)
{
    return (volatile DevoStatus*)(g_devo.sectionView + DEVO_OFF_STATUS);
}

static void do_scan(void)
{
    volatile DevoStatus* st = status_hdr();
    volatile DevoConfig* cfg = (volatile DevoConfig*)(g_devo.sectionView + DEVO_OFF_CONFIG);

    st->scanState = DEVO_SCAN_RUNNING;

    char name[16];
    dv_memset(name, 0, sizeof name);
    u32 n = 0;
    while (n < 15 && cfg->gameImageName[n])
    {
        wchar_t c = cfg->gameImageName[n];
        name[n] = (c < 128) ? (char)c : '?';
        n++;
    }
    if (!n) { st->scanError = DEVO_SCANERR_NOTFOUND; st->scanState = DEVO_SCAN_FAILED; g_devo.scanDone = 1; return; }

    if (!g_devo.rangeCount && phys_ranges_init() != 0)
    {
        st->scanError = DEVO_SCANERR_NORANGES;
        st->scanState = DEVO_SCAN_FAILED;
        g_devo.scanDone = 1;
        return;
    }

    int rc = cr3_recover(name);
    if (rc == 0)
    {
        st->gameCr3 = g_devo.gameCr3;
        st->gameBase = g_devo.gameBase;
        st->eprocessPa = g_devo.eprocessPa;
        st->scanError = DEVO_SCANERR_NONE;
        st->scanState = DEVO_SCAN_READY;
    }
    else
    {
        st->scanError = (rc == -2) ? DEVO_SCANERR_NOTFOUND
                        : (rc == -1) ? DEVO_SCANERR_NORANGES
                        : DEVO_SCANERR_NOVALIDPAIR;
        st->scanState = DEVO_SCAN_FAILED;
    }
    g_devo.scanDone = 1;
}

static void thread_loop(void)
{
    volatile DevoStatus* st = status_hdr();
    volatile DevoConfig* cfg = (volatile DevoConfig*)(g_devo.sectionView + DEVO_OFF_CONFIG);
    volatile DevoBatch* batch = (volatile DevoBatch*)(g_devo.sectionView + DEVO_OFF_BATCH);

    // publish identity
    st->magic = DEVO_MAGIC_STATUS;
    st->buildNumber = g_devo.buildNumber;
    st->imageKernelBase = g_devo.imageKernelBase;
    st->imagePoolBase = (u64)g_devo.imageBase;
    st->threadCid = g_devo.threadCid;
    st->scanState = DEVO_SCAN_IDLE;
    st->scrubState = DEVO_SCRUB_PENDING;

    u32 pollUs = cfg->pollUs;
    if (pollUs < 100) pollUs = 100;
    if (pollUs > 10000) pollUs = 10000;
    LARGE_INTEGER interval;
    interval.QuadPart = -(LONGLONG)pollUs * 10;   // 100ns units, relative

    for (;;)
    {
        // runner-signaled scrub (backends closed by now)
        if (!g_devo.scrubDone &&
            ((cfg->runnerFlags & DEVO_RUNFL_SCRUB_NOW) || g_devo.scrubPending))
        {
            scrub_run();
            g_devo.scrubDone = 1;
            g_devo.scrubPending = 0;
        }

        // scan state machine (triggered by SCAN op or a failed rescan)
        if (st->scanState == DEVO_SCAN_RUNNING && !g_devo.scanDone)
            do_scan();

        // batch work
        if (batch->seq != batch->done)
        {
            rd_process_batch();
            KeMemoryBarrier();
            batch->done = batch->seq;
        }

        KeDelayExecutionThread(KernelMode, FALSE, &interval);
    }
}

void comms_thread(void* ctx)
{
    g_devo.imageBase = (u8*)ctx;

    if (phys_ranges_init() != 0) { /* reads still possible via ranges=0 fail */ }
    nt_init();

    if (comms_init() != 0)
    {
        // No section: park forever. The ESP will see no status magic.
        LARGE_INTEGER interval;
        interval.QuadPart = -10000;   // 1ms
        for (;;)
            KeDelayExecutionThread(KernelMode, FALSE, &interval);
    }

    thread_loop();
    PsTerminateSystemThread(0);
}
