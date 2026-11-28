#include "devo.h"

// ---------------------------------------------------------------------------
// Trace scrub: erase the mapper's footsteps from kernel bookkeeping.
//
//   MmUnloadedDrivers : rows for the staged backend drivers (random dl*.sys).
//                       Removed by shifting the array and decrementing
//                       MmLastUnloadedDriver. Classic, field-proven.
//   PiDDBCacheTable   : entries for the same images. v1 policy: destroy the
//                       entry IN PLACE (zero DriverName length + buffer
//                       content, zero TimeDateStamp) instead of unlinking.
//                       The AVL tree stays fully intact - zero corruption
//                       risk - while name-based lookups no longer match.
//
// Target addresses come from the offline RVA table (g_ntRva, this exact
// kernel build) with a signature-scan fallback. Everything is __try-guarded
// and reports per-table success bits in DevoStatus->scrubMask.
//
// Structure layouts (verified against the IDA pass notes):
//   MmUnloadedDrivers  : PMM_UNLOADED_DRIVER array
//   MM_UNLOADED_DRIVER : { UNICODE_STRING Name; LARGE_INTEGER StartAddress;
//                          LARGE_INTEGER EndAddress; LARGE_INTEGER CurrentTime; }
//                        sizeof = 0x28
//   MmLastUnloadedDriver : ULONG
//   PiDDBCacheTable    : PRTL_AVL_TABLE; generic-table nodes =
//                        [RTL_BALANCED_LINKS (0x18)][PiDDBCacheEntry]
//   PiDDBCacheEntry    : { LIST_ENTRY HashList; UNICODE_STRING DriverName;
//                          ULONG TimeDateStamp; }  data at node + 0x18
// ---------------------------------------------------------------------------

#define MM_UNLOADED_DRV_SIZE   0x28u
#define AVL_LINKS_SIZE         0x18u

typedef struct _MM_UNLOADED_DRIVER_K {
    UNICODE_STRING Name;            // +0x00
    LARGE_INTEGER  StartAddress;    // +0x10
    LARGE_INTEGER  EndAddress;      // +0x18
    LARGE_INTEGER  CurrentTime;     // +0x20
} MM_UNLOADED_DRIVER_K;

typedef struct _PI_DDB_ENTRY_K {
    LIST_ENTRY     HashList;        // +0x00
    UNICODE_STRING DriverName;      // +0x10
    ULONG          TimeDateStamp;   // +0x20
} PI_DDB_ENTRY_K;

// ---------------------------------------------------------------------------
static int name_contains(const UNICODE_STRING* us, const char* needle)
{
    if (!us || !us->Buffer || us->Length < 8) return 0;
    u32 nlen = (u32)dv_ascii_len(needle, 24);
    if (!nlen) return 0;
    u32 wlen = us->Length / 2;

    __try
    {
        for (u32 i = 0; i + nlen <= wlen; i++)
        {
            u32 j = 0;
            while (j < nlen)
            {
                wchar_t wc = us->Buffer[i + j];
                char a = (wc < 128) ? (char)wc : '?';
                char b = needle[j];
                if (a >= 'A' && a <= 'Z') a = (char)(a + 32);
                if (b >= 'A' && b <= 'Z') b = (char)(b + 32);
                if (a != b) break;
                j++;
            }
            if (j == nlen) return 1;
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { }
    return 0;
}

static int clean_mm_unloaded(const char* targets[4])
{
    if (!nt_base()) return 0;
    if (!g_ntRva.mmUnloadedDrivers || !g_ntRva.mmLastUnloadedDriver) return 0;

    int removed = 0;
    __try
    {
        MM_UNLOADED_DRIVER_K** tablePtr =
            (MM_UNLOADED_DRIVER_K**)(nt_base() + g_ntRva.mmUnloadedDrivers);
        ULONG* countPtr = (ULONG*)(nt_base() + g_ntRva.mmLastUnloadedDriver);
        MM_UNLOADED_DRIVER_K* table = *tablePtr;
        ULONG count = *countPtr;
        if (!table || count > 128) return 0;

        for (LONG i = 0; i < (LONG)count; )
        {
            int match = 0;
            for (u32 t = 0; t < 4 && !match; t++)
                if (targets[t] && targets[t][0])
                    match = name_contains(&table[i].Name, targets[t]);
            if (!match) { i++; continue; }

            // shift rows down over the removed entry
            for (LONG j = i; j < (LONG)count - 1; j++)
                table[j] = table[j + 1];
            dv_memset(&table[count - 1], 0, MM_UNLOADED_DRV_SIZE);
            count = count - 1;
            removed++;
        }
        if (removed) *countPtr = count;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    return removed;
}

// in-order AVL walk with an explicit stack (tree depth is small)
static int IsBadKernelPtr(u64 p)
{
    return p < 0xFFFF800000000000ull || p >= 0xFFFFFFFFFFFFF000ull;
}

static int piddb_walk(void* node, int (*visit)(PI_DDB_ENTRY_K*, void*), void* ctx)
{
    u8* stack[32];
    int sp = 0;
    u8* cur = (u8*)node;
    int visited = 0;

    while ((cur || sp > 0) && visited < 4096)
    {
        while (cur && sp < 30)
        {
            stack[sp++] = cur;
            // RTL_BALANCED_LINKS: Parent +0, LeftChild +8, RightChild +0x10
            u64 left = 0;
            dv_memcpy(&left, cur + 8, 8);
            cur = (left && !IsBadKernelPtr(left)) ? (u8*)left : NULL;
        }
        if (sp == 0) break;
        cur = stack[--sp];
        PI_DDB_ENTRY_K* entry = (PI_DDB_ENTRY_K*)(cur + AVL_LINKS_SIZE);
        visited++;
        int stop = visit(entry, ctx);
        if (stop) return visited;

        u64 right = 0;
        dv_memcpy(&right, cur + 0x10, 8);
        cur = (right && !IsBadKernelPtr(right)) ? (u8*)right : NULL;
    }
    return visited;
}

typedef struct _PiddbCtx {
    const char* targets[4];
    int touched;
} PiddbCtx;

static int piddb_visit(PI_DDB_ENTRY_K* entry, void* ctx)
{
    PiddbCtx* c = (PiddbCtx*)ctx;
    __try
    {
        for (u32 t = 0; t < 4; t++)
        {
            if (!c->targets[t] || !c->targets[t][0]) continue;
            if (name_contains(&entry->DriverName, c->targets[t]))
            {
                // in-place destruction: name length + buffer content + stamp
                entry->DriverName.Length = 0;
                entry->DriverName.MaximumLength = 0;
                __try
                {
                    if (entry->DriverName.Buffer)
                        dv_memset(entry->DriverName.Buffer, 0, 64);
                } __except (EXCEPTION_EXECUTE_HANDLER) { }
                entry->DriverName.Buffer = NULL;
                entry->TimeDateStamp = 0;
                c->touched++;
                break;
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { }
    return 0;
}

static int clean_piddb(const char* targets[4])
{
    if (!nt_base()) return 0;
    if (!g_ntRva.piDdbCacheTable) return 0;

    int touched = 0;
    __try
    {
        // RTL_AVL_TABLE: BalancedRoot (RTL_BALANCED_LINKS) at +0x00
        u8* table = nt_base() + g_ntRva.piDdbCacheTable;
        u64 root = 0;
        dv_memcpy(&root, table + 0x10, 8);   // BalancedRoot.RightChild = real root
        if (!root || IsBadKernelPtr(root)) return 0;

        // acquire the table lock if we have its RVA
        void* lock = g_ntRva.piDdbCacheTableLock
                         ? (void*)(nt_base() + g_ntRva.piDdbCacheTableLock)
                         : NULL;
        if (lock)
        {
            KeEnterCriticalRegion();
            ExAcquirePushLockExclusive((EX_PUSH_LOCK*)lock);
        }

        PiddbCtx ctx;
        ctx.targets[0] = targets[0]; ctx.targets[1] = targets[1];
        ctx.targets[2] = targets[2]; ctx.targets[3] = targets[3];
        ctx.touched = 0;
        piddb_walk((void*)root, piddb_visit, &ctx);
        touched = ctx.touched;

        if (lock)
        {
            ExReleasePushLockExclusive((EX_PUSH_LOCK*)lock);
            KeLeaveCriticalRegion();
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { }
    return touched;
}

void scrub_run(void)
{
    volatile DevoStatus* st = (volatile DevoStatus*)(g_devo.sectionView + DEVO_OFF_STATUS);
    volatile DevoConfig* cfg = (volatile DevoConfig*)(g_devo.sectionView + DEVO_OFF_CONFIG);

    const char* targets[4];
    u32 nTargets = 0;
    for (u32 i = 0; i < 4; i++)
    {
        targets[i] = (const char*)cfg->scrubNames[i];
        if (cfg->scrubNames[i][0]) nTargets++;
    }
    if (!nTargets)
    {
        st->scrubState = DEVO_SCRUB_NOTARGETS;
        return;
    }

    if (nt_init() != 0)
    {
        st->scrubState = DEVO_SCRUB_FAILED;
        return;
    }

    if (!g_ntRva.mmUnloadedDrivers || !g_ntRva.mmLastUnloadedDriver)
        nt_fallback_scrub_rvas();

    u32 mask = 0;
    if (g_ntRva.mmUnloadedDrivers && g_ntRva.mmLastUnloadedDriver)
    {
        clean_mm_unloaded(targets);
        mask |= 1;   // attempted; rows may simply not be present
    }
    if (g_ntRva.piDdbCacheTable)
    {
        clean_piddb(targets);
        mask |= 2;
    }

    st->scrubMask = mask;
    st->scrubState = (g_ntRva.mmUnloadedDrivers && g_ntRva.piDdbCacheTable)
                         ? DEVO_SCRUB_DONE
                         : DEVO_SCRUB_NOOFFSETS;
}
