#include "devo.h"

// ---------------------------------------------------------------------------
// Physical memory: ranges, cached MmMapIoSpace windows, reads, scanner.
//
// All accesses go through MmMapIoSpace(PA, len, MmCached) windows kept in a
// small cache (single consumer thread => no locking). Physical reads never
// touch the guest VM subsystem, so there are no page faults on game pages
// and no ETW traces.
// ---------------------------------------------------------------------------

static void win_evict_all(void)
{
    for (u32 i = 0; i < 32; i++)
    {
        if (g_devo.win[i].va)
        {
            MmUnmapIoSpace(g_devo.win[i].va, 0x1000);
            g_devo.win[i].va = NULL;
            g_devo.win[i].pa = 0;
        }
    }
    g_devo.winNext = 0;
}

void phys_unmap_all(void) { win_evict_all(); }

int phys_ranges_init(void)
{
    PPHYSICAL_MEMORY_RANGE ranges = MmGetPhysicalMemoryRanges();
    if (!ranges) return -1;

    u32 n = 0;
    while (ranges[n].BaseAddress.QuadPart || ranges[n].NumberOfBytes.QuadPart) n++;
    if (!n)
    {
        ExFreePool(ranges);
        return -1;
    }

    g_devo.rangeStarts = (u64*)ExAllocatePoolWithTag(0 /* NonPagedPool, exec */,
                                                     2ull * n * sizeof(u64), 'TqRa');
    if (!g_devo.rangeStarts)
    {
        ExFreePool(ranges);
        return -1;
    }
    g_devo.rangeEnds = g_devo.rangeStarts + n;
    g_devo.rangeCount = n;

    u64 maxPa = 0;
    for (u32 i = 0; i < n; i++)
    {
        u64 start = (u64)ranges[i].BaseAddress.QuadPart;
        u64 len   = (u64)ranges[i].NumberOfBytes.QuadPart;
        g_devo.rangeStarts[i] = start;
        g_devo.rangeEnds[i]   = start + len;
        if (start + len > maxPa) maxPa = start + len;
    }
    g_devo.maxPhysAddr = maxPa;
    ExFreePool(ranges);
    return 0;
}

// Map a 4KB-aligned window containing `pa` (one page). Cache-aware.
static u8* map_page(u64 pa)
{
    u64 page = pa & ~0xFFFull;
    for (u32 i = 0; i < 32; i++)
    {
        if (g_devo.win[i].va && g_devo.win[i].pa == page)
            return g_devo.win[i].va;   // hit (hot slots stay hot enough at 32)
    }
    // miss: take the next slot (round robin)
    u32 slot = g_devo.winNext;
    if (g_devo.win[slot].va)
        MmUnmapIoSpace(g_devo.win[slot].va, 0x1000);
    PHYSICAL_ADDRESS paddr;
    paddr.QuadPart = (LONGLONG)page;
    u8* va = (u8*)MmMapIoSpace(paddr, 0x1000, MmCached);
    if (!va) return NULL;
    g_devo.win[slot].pa = page;
    g_devo.win[slot].va = va;
    g_devo.winNext = (slot + 1) & 31;
    return va;
}

int phys_read(u64 pa, void* out, u32 len)
{
    if (!out || !len) return -1;
    u8* dst = (u8*)out;
    while (len)
    {
        u8* win = map_page(pa);
        if (!win) return -1;
        u32 off = (u32)(pa & 0xFFF);
        u32 chunk = 0x1000 - off;
        if (chunk > len) chunk = len;
        __try { dv_memcpy(dst, win + off, chunk); }
        __except (EXCEPTION_EXECUTE_HANDLER) { return -1; }
        dst += chunk;
        pa += chunk;
        len -= chunk;
    }
    return 0;
}

int phys_read_u64(u64 pa, u64* out) { return phys_read(pa, out, 4 * 2); }
int phys_read_u32(u64 pa, u32* out) { return phys_read(pa, out, 4); }
int phys_read_u16(u64 pa, u16* out) { return phys_read(pa, out, 2); }
int phys_read_u8(u64 pa, u8* out)  { return phys_read(pa, out, 1); }

// ---------------------------------------------------------------------------
// Full-RAM scan for an 8-byte value at 8-byte alignment (ImageFileName is
// 8-aligned in EPROCESS on every layout we care about). 2MB windows,
// sequential map/scan/unmap. ~2-4s one-time on 32GB.
// ---------------------------------------------------------------------------
int phys_scan_u64(u64 pattern, dv_scan_cb cb, void* ctx)
{
    if (!g_devo.rangeCount) return -1;

    for (u32 r = 0; r < g_devo.rangeCount; r++)
    {
        u64 start = (g_devo.rangeStarts[r] + 0x1FFFFFull) & ~0x1FFFFFull; // 2MB align up
        u64 end   = g_devo.rangeEnds[r] & ~0x1FFFFFull;                   // 2MB align down
        for (u64 pa = start; pa < end; pa += 0x200000)
        {
            PHYSICAL_ADDRESS paddr;
            paddr.QuadPart = (LONGLONG)pa;
            u8* win = (u8*)MmMapIoSpace(paddr, 0x200000, MmCached);
            if (!win) continue;
            __try
            {
                for (u64 o = 0; o + 8 <= 0x200000; o += 8)
                {
                    if (*(u64*)(win + o) == pattern)
                    {
                        int stop = cb(pa + o, ctx);
                        if (stop) { MmUnmapIoSpace(win, 0x200000); return 0; }
                    }
                }
            }
            __except (EXCEPTION_EXECUTE_HANDLER) { }
            MmUnmapIoSpace(win, 0x200000);
        }
    }
    return 0;
}
