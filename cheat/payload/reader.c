#include "devo.h"

// ---------------------------------------------------------------------------
// VA->PA translation through the game's real page tables + batch reader.
// Reads are physical (MmMapIoSpace windows): no game-context entry, no page
// faults on game pages, no ETW kernel memory traces.
// ---------------------------------------------------------------------------

#define PML4E(va)  ((va >> 39) & 0x1FF)
#define PDPTE(va)  ((va >> 30) & 0x1FF)
#define PDE(va)    ((va >> 21) & 0x1FF)
#define PTE(va)    ((va >> 12) & 0x1FF)
#define PA_MASK    0x000FFFFFFFFFF000ull

int rd_translate(u64 cr3, u64 va, u64* paOut)
{
    u64 pml4 = cr3 & PA_MASK;
    u64 e = 0;

    if (phys_read_u64(pml4 + 8ull * PML4E(va), &e) != 0) return -1;
    if (!(e & 1)) return -1;
    u64 pdpt = e & PA_MASK;

    if (phys_read_u64(pdpt + 8ull * PDPTE(va), &e) != 0) return -1;
    if (!(e & 1)) return -1;
    if (e & 0x80)   // 1GB large page
    {
        *paOut = (e & 0x000FFFFFC0000000ull) + (va & 0x3FFFFFFFull);
        return 0;
    }
    u64 pd = e & PA_MASK;

    if (phys_read_u64(pd + 8ull * PDE(va), &e) != 0) return -1;
    if (!(e & 1)) return -1;
    if (e & 0x80)   // 2MB large page
    {
        *paOut = (e & 0x000FFFFFFFE00000ull) + (va & 0x1FFFFFull);
        return 0;
    }
    u64 pt = e & PA_MASK;

    if (phys_read_u64(pt + 8ull * PTE(va), &e) != 0) return -1;
    if (!(e & 1)) return -1;

    *paOut = (e & PA_MASK) + (va & 0xFFF);
    return 0;
}

int rd_read_va(u64 va, void* out, u32 len)
{
    if (!g_devo.gameCr3) return -1;
    u8* dst = (u8*)out;
    while (len)
    {
        u64 pa = 0;
        if (rd_translate(g_devo.gameCr3, va, &pa) != 0) return -1;
        u32 chunk = 0x1000 - (u32)(va & 0xFFF);
        if (chunk > len) chunk = len;
        if (phys_read(pa, dst, chunk) != 0) return -1;
        dst += chunk;
        va += chunk;
        len -= chunk;
    }
    return 0;
}

static volatile DevoBatch* batch_hdr(void)
{
    return (volatile DevoBatch*)(g_devo.sectionView + DEVO_OFF_BATCH);
}

// Batch processing. SCAN/SCRUB ops are ACKed immediately and deferred to the
// main loop (async state machine, the user polls status fields).
void rd_process_batch(void)
{
    volatile DevoBatch* b = batch_hdr();
    u32 count = b->count;
    if (count > DEVO_MAX_REQS) count = DEVO_MAX_REQS;

    u32 firstFail = DEVO_REQ_OK;

    for (u32 i = 0; i < count; i++)
    {
        volatile DevoReq* r = &b->reqs[i];
        u32 op = r->op;
        r->status = DEVO_REQ_OK;

        if (op == DEVO_OP_PING)
        {
            continue;
        }
        else if (op == DEVO_OP_SCAN)
        {
            g_devo.scanDone = 0;
            ((volatile DevoStatus*)(g_devo.sectionView + DEVO_OFF_STATUS))->scanState = DEVO_SCAN_RUNNING;
            continue;
        }
        else if (op == DEVO_OP_SCRUB)
        {
            // rerun scrub on demand
            g_devo.scrubPending = 1;
            continue;
        }
        else if (op == DEVO_OP_READ)
        {
            u64 va = r->va;
            u32 size = r->size;
            u64 dstOff = r->dstOffset;
            if (!g_devo.gameCr3)
            {
                r->status = DEVO_REQ_BADTRAN;
                if (firstFail == DEVO_REQ_OK) firstFail = DEVO_REQ_BADTRAN;
                continue;
            }
            if (dstOff + size > DEVO_SECTION_SIZE || !size || size > 0x400000)
            {
                r->status = DEVO_REQ_BADRANGE;
                if (firstFail == DEVO_REQ_OK) firstFail = DEVO_REQ_BADRANGE;
                continue;
            }
            u8* dst = g_devo.sectionView + dstOff;
            u32 remain = size;
            u32 fail = 0;
            while (remain)
            {
                u64 pa = 0;
                if (rd_translate(g_devo.gameCr3, va, &pa) != 0) { fail = 1; break; }
                u32 chunk = 0x1000 - (u32)(va & 0xFFF);
                if (chunk > remain) chunk = remain;
                if (phys_read(pa, dst, chunk) != 0) { fail = 1; break; }
                dst += chunk;
                va += chunk;
                remain -= chunk;
            }
            r->status = fail ? DEVO_REQ_BADTRAN : DEVO_REQ_OK;
            if (fail && firstFail == DEVO_REQ_OK) firstFail = DEVO_REQ_BADTRAN;
        }
        else
        {
            r->status = DEVO_REQ_BADRANGE;
            if (firstFail == DEVO_REQ_OK) firstFail = DEVO_REQ_BADRANGE;
        }
    }

    b->lastStatus = firstFail;
}
