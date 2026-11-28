#include "devo.h"

// ---------------------------------------------------------------------------
// ntoskrnl discovery + per-build RVA table + pattern scanning.
//
// The RVA table is derived OFFLINE for this machine's exact kernel build via
// IDA (see eac/research-2026-11-28-dl-mapper.md). The payload only ever runs
// on this box; a build-number mismatch is reported loudly and scrub refuses.
// ---------------------------------------------------------------------------

DevoState g_devo = { 0 };

NtRvaTable g_ntRva = {
    // Derived from the public PDB for THIS exact kernel build (26300,
    // ntkrnlmp.pdb GUID D9499DA34CF930A1AE6C5B9B7D5BB9FB1, msdl):
    //   MmUnloadedDrivers    VA 0x140EF5730 -> RVA 0xEF5730
    //   MmLastUnloadedDriver VA 0x140EF5738 -> RVA 0xEF5738
    //   PiDDBCacheTable      VA 0x140FDB490 -> RVA 0xFDB490
    //   PiDDBCacheTableLock  not present in publics; v1 policy is lock-free
    //   in-place name destruction (torn reads see Length=0 = no match).
    .mmUnloadedDrivers    = 0xEF5730u,
    .mmLastUnloadedDriver = 0xEF5738u,
    .piDdbCacheTable      = 0xFDB490u,
    .piDdbCacheTableLock  = 0u,
};

static u8* g_ntBase = NULL;
static u32 g_ntBuild = 0;

u8* nt_base(void) { return g_ntBase; }
u32 nt_build(void) { return g_ntBuild; }

void* nt_routine(const wchar_t* name)
{
    UNICODE_STRING us;
    RtlInitUnicodeString(&us, (PCWSTR)name);
    return MmGetSystemRoutineAddress(&us);
}

// Find an exported USHORT variable in ntoskrnl and deref it.
static int nt_read_export_ushort(const wchar_t* name, u16* out)
{
    u16* p = (u16*)nt_routine(name);
    if (!p) return -1;
    __try { *out = *p; } __except (EXCEPTION_EXECUTE_HANDLER) { return -1; }
    return 0;
}

int nt_init(void)
{
    if (g_ntBase && g_ntBuild) return 0;

    // NtBuildNumber: exported USHORT. Use it as the anchor for the image walk.
    u16 build = 0;
    if (nt_read_export_ushort(L"NtBuildNumber", &build) != 0)
        return -1;
    // Walk back from the export's page to the PE header.
    u8* p = (u8*)nt_routine(L"NtBuildNumber");
    if (!p) return -1;
    u8* page = (u8*)((u64)p & ~0xFFFull);
    u8* base = NULL;
    for (u32 i = 0; i < 0x800; i++)   // nt's .text is far into the image; generous cap
    {
        u16 mz = 0;
        __try { mz = *(u16*)(page - (u64)i * 0x1000); }
        __except (EXCEPTION_EXECUTE_HANDLER) { break; }
        if (mz == 0x5A4D)
        {
            u8* cand = page - (u64)i * 0x1000;
            __try
            {
                u32 lfanew = *(u32*)(cand + 0x3C);
                if ((u64)lfanew < 0x400)
                {
                    u32 sig = *(u32*)(cand + lfanew);
                    if (sig == 0x00004550) { base = cand; break; }
                }
            }
            __except (EXCEPTION_EXECUTE_HANDLER) { }
        }
    }
    if (!base) return -1;

    g_ntBase = base;
    g_ntBuild = (u32)build;
    g_devo.buildNumber = (u32)build;
    return 0;
}

// ---------------------------------------------------------------------------
// Pattern scan over nt .text (used only as a fallback when RVAs are absent).
// mask: 'x' = literal, '?' = wildcard. Returns 0 on hit.
// ---------------------------------------------------------------------------
static u8* nt_scan_text(const u8* pat, const char* mask, u32 len)
{
    if (!g_ntBase) return NULL;
    __try
    {
        u32 lfanew = *(u32*)(g_ntBase + 0x3C);
        u8* nt = g_ntBase + lfanew;
        u32 optSize = *(u32*)(nt + 0x54);            // sizeof optional header
        u16 numSec = *(u16*)(nt + 0x6);
        u8* sec = nt + 0x18 + optSize;               // first section header
        for (u32 s = 0; s < numSec; s++)
        {
            u8* sh = sec + (u64)s * 40;
            u32 chars = *(u32*)(sh + 0x24);
            u32 vsize = *(u32*)(sh + 0x8);
            u32 rva   = *(u32*)(sh + 0xC);
            if ((chars & 0x20000000) /*EXECUTE*/ && vsize > len)   // .text
            {
                u8* hay = g_ntBase + rva;
                for (u64 i = 0; i + len < vsize; i++)
                {
                    u32 j = 0;
                    while (j < len && (mask[j] == '?' || hay[i + j] == pat[j])) j++;
                    if (j == len) return hay + i;
                }
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { }
    return NULL;
}

// Fallback resolution of MmUnloadedDrivers / MmLastUnloadedDriver.
// Signature: lea reg, [MmUnloadedDrivers] / mov r?d, [MmLastUnloadedDriver]
// inside MiRememberUnloadedDriver's prologue (Win10/11 family).
static const u8 kSigMmUnloaded[] = { 0x48, 0x8D, 0x35, 0, 0, 0, 0, 0x4C, 0x8B, 0x05 };
static const char kMaskMmUnloaded[] = "xxx????xxx";
static const u8 kSigLastUnloaded[] = { 0x4C, 0x8B, 0x05, 0, 0, 0, 0, 0x48, 0x8D };
static const char kMaskLastUnloaded[] = "xxx????xx";

typedef struct _RipHit { u8* site; u64 disp; } RipHit;

static int rip_at(u8* site, const u8* pat, const char* mask, u32 len, u32 dispOff, RipHit* out)
{
    u32 j = 0;
    while (j < len && (mask[j] == '?' || site[j] == pat[j])) j++;
    if (j != len) return -1;
    i32 disp = 0;
    dv_memcpy(&disp, site + dispOff, 4);
    out->site = site;
    out->disp = (i64)disp;
    return 0;
}

// Called from scrub.c when g_ntRva is missing entries. Best effort.
int nt_fallback_scrub_rvas(void)
{
    if (!g_ntBase && nt_init() != 0) return -1;
    u8* text = g_ntBase; // scans whole image sections itself
    (void)text;

    u8* hit = nt_scan_text(kSigMmUnloaded, kMaskMmUnloaded, sizeof kSigMmUnloaded);
    if (hit)
    {
        RipHit rh;
        if (rip_at(hit, kSigMmUnloaded, kMaskMmUnloaded, sizeof kSigMmUnloaded, 3, &rh) == 0)
        {
            u8* target = hit + 7 + rh.disp;   // rip = site+leninsn(7) + disp
            g_ntRva.mmUnloadedDrivers = (u32)((u64)target - (u64)g_ntBase);
        }
    }
    hit = nt_scan_text(kSigLastUnloaded, kMaskLastUnloaded, sizeof kSigLastUnloaded);
    if (hit)
    {
        RipHit rh;
        if (rip_at(hit, kSigLastUnloaded, kMaskLastUnloaded, sizeof kSigLastUnloaded, 3, &rh) == 0)
        {
            u8* target = hit + 7 + rh.disp;
            g_ntRva.mmLastUnloadedDriver = (u32)((u64)target - (u64)g_ntBase);
        }
    }
    return (g_ntRva.mmUnloadedDrivers && g_ntRva.mmLastUnloadedDriver) ? 0 : -1;
}
