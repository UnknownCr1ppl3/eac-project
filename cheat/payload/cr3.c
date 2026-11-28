#include "devo.h"

// ---------------------------------------------------------------------------
// Game CR3 recovery for EAC-protected Rust (Puka12's method, UC 768850).
//
// EAC (Rust) poisons EPROCESS->DirectoryTableBase and UserDirectoryTableBase
// (impossible PAs, bits >= 52), hooks PsLookupProcessByProcessId for protected
// PIDs (deliberate 0x1E), and tripwires KeStackAttachProcess. This module
// never touches any of that:
//
//   1. physical RAM scan for the ImageFileName 8-byte prefix (8-aligned)
//   2. candidate EPROCESS bases: walk back 8-aligned for KPROCESS Type==0x04
//   3. DTB candidates: KPROCESS+0x28 / +0x388 raw values masked to 52 bits
//      (high-bit poisoning falls to the mask)
//   4. image-base candidates: SectionBaseAddress/Peb offsets (per-build),
//      filtered to canonical user VAs
//   5. pair validation: translate image base through candidate DTB -> "MZ"
//
// Zero kernel APIs, zero attaches, zero EPROCESS->DTB trust.
// ---------------------------------------------------------------------------

typedef struct _ScanHit {
    u64 pa;
} ScanHit;

typedef struct _ScanCtx {
    ScanHit hits[32];
    u32     n;
    char    name[16];
    u32     nameLen;
} ScanCtx;

#define MAX_EPROC_CAND 24
#define MAX_DTB_CAND   16
#define MAX_BASE_CAND  24

static const u32 kSecBaseOffsets[] = { 0x2b0, 0x2c0, 0x300, 0x340, 0x520 };
static const u32 kPebOffsets[]     = { 0x2e0, 0x338, 0x5c0, 0x628 };
static const u32 kDtbOffsets[]     = { 0x28, 0x158 };  // KPROCESS DTB / UserDTB (26300 PDB)

// exact ImageFileName offset for this build (26300 PDB); walk-back covers others
#define EPROC_IMAGE_NAME_OFF 0x338u

static int is_user_va(u64 v)
{
    return v >= 0x10000 && v < 0x7FFFFFFEFFFFull && !(v & 0xFFF0000000000000ull);
}

static int hit_cb(u64 hitPa, void* ctx)
{
    ScanCtx* c = (ScanCtx*)ctx;
    if (c->n >= 32) return 0;

    // verify the tail of the name (pattern matched the first 8 bytes)
    if (c->nameLen > 8)
    {
        u8 tail[8];
        u32 tailLen = c->nameLen - 8;
        if (tailLen > 8) tailLen = 8;
        if (phys_read(hitPa + 8, tail, tailLen) != 0) return 0;
        if (dv_memcmp(tail, c->name + 8, tailLen) != 0) return 0;
    }

    c->hits[c->n].pa = hitPa;
    c->n++;
    return 0;   // keep scanning (stale copies get filtered by validation)
}

// Validate one (dtb, imageBase) pair.
static int validate_pair(u64 dtb, u64 imageBase)
{
    u64 pa = 0;
    if (rd_translate(dtb, imageBase, &pa) != 0) return 0;
    u16 mz = 0;
    if (phys_read_u16(pa, &mz) != 0) return 0;
    if (mz != 0x5A4D) return 0;

    // sanity: KUSER_SHARED_DATA must translate too (present in every user DTB)
    u64 ksdPa = 0;
    if (rd_translate(dtb, 0x7FFE0000ull, &ksdPa) != 0) return 0;
    if (ksdPa == 0) return 0;
    return 1;
}

int cr3_recover(const char* asciiName)
{
    if (!g_devo.rangeCount) return -1;
    if (!asciiName || !asciiName[0]) return -1;

    ScanCtx ctx;
    dv_memset(&ctx, 0, sizeof ctx);
    for (u32 i = 0; i < 15 && asciiName[i]; i++) ctx.name[i] = asciiName[i];
    ctx.nameLen = (u32)dv_ascii_len(ctx.name, 15);
    if (ctx.nameLen < 4) return -1;

    // 8-byte scan pattern from the first 8 chars (pad with 0 if shorter).
    u64 pattern = 0;
    for (u32 i = 0; i < 8; i++)
        ((u8*)&pattern)[i] = (i < ctx.nameLen) ? ctx.name[i] : 0;

    phys_scan_u64(pattern, hit_cb, &ctx);
    if (!ctx.n) return -2;   // name not present (game not running)

    u64 eprocCand[MAX_EPROC_CAND];
    u32 nEproc = 0;

    // exact-offset candidate first (26300 PDB), then generic walk-back
    if (nEproc < MAX_EPROC_CAND && ctx.hits[0].pa > EPROC_IMAGE_NAME_OFF)
        eprocCand[nEproc++] = ctx.hits[0].pa - EPROC_IMAGE_NAME_OFF;

    for (u32 h = 0; h < ctx.n && nEproc < MAX_EPROC_CAND; h++)
    {
        u64 hitPa = ctx.hits[h].pa;

        // walk back 8-aligned for KPROCESS Type == 0x04 (process object)
        for (u32 k = 1; k <= 0x200 && nEproc < MAX_EPROC_CAND; k++)
        {
            u64 candPa = hitPa - (u64)k * 8;
            if (candPa < 0x1000) break;
            u8 type = 0;
            if (phys_read_u8(candPa, &type) != 0) break;
            if (type != 0x04) continue;

            // dedup
            int dup = 0;
            for (u32 e = 0; e < nEproc; e++)
                if (eprocCand[e] == candPa) { dup = 1; break; }
            if (dup) continue;
            eprocCand[nEproc++] = candPa;
        }
    }
    if (!nEproc) return -3;

    for (u32 e = 0; e < nEproc; e++)
    {
        u64 ep = eprocCand[e];

        // DTB candidates (masked to 52 bits strips the poison bits)
        u64 dtbCand[MAX_DTB_CAND];
        u32 nDtb = 0;
        for (u32 d = 0; d < sizeof kDtbOffsets / sizeof kDtbOffsets[0]; d++)
        {
            u64 raw = 0;
            if (phys_read_u64(ep + kDtbOffsets[d], &raw) != 0) continue;
            u64 masked = raw & 0x000FFFFFFFFFF000ull;
            if (!masked || masked >= g_devo.maxPhysAddr) continue;
            dtbCand[nDtb++] = masked;
        }
        if (!nDtb) continue;

        // image-base candidates
        u64 baseCand[MAX_BASE_CAND];
        u32 nBase = 0;
        for (u32 s = 0; s < sizeof kSecBaseOffsets / sizeof kSecBaseOffsets[0]; s++)
        {
            u64 v = 0;
            if (phys_read_u64(ep + kSecBaseOffsets[s], &v) != 0) continue;
            if (!is_user_va(v)) continue;
            baseCand[nBase++] = v & ~0xFFFull;
        }
        for (u32 p = 0; p < sizeof kPebOffsets / sizeof kPebOffsets[0]; p++)
        {
            u64 peb = 0;
            if (phys_read_u64(ep + kPebOffsets[p], &peb) != 0) continue;
            if (!is_user_va(peb)) continue;
            u64 ib = 0;
            if (phys_read_u64(peb + 0x10, &ib) != 0) continue;   // PEB->ImageBaseAddress
            if (!is_user_va(ib)) continue;
            baseCand[nBase++] = ib & ~0xFFFull;
        }
        if (!nBase) continue;

        for (u32 d = 0; d < nDtb; d++)
        {
            for (u32 b = 0; b < nBase; b++)
            {
                if (validate_pair(dtbCand[d], baseCand[b]))
                {
                    g_devo.gameCr3     = dtbCand[d];
                    g_devo.gameBase    = baseCand[b];
                    g_devo.eprocessPa  = ep;
                    return 0;
                }
            }
        }
    }
    return -3;
}
