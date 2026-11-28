#include "devo.h"

// ---------------------------------------------------------------------------
// DevoEntry: the mapped image's entry point.
//
// Called by the mapper's hijack leg as DevoEntry(imageBase, 0, 0) in the
// RUNNER's process context at PASSIVE_LEVEL. Contract (AmdMap):
//   - return 0 on success; the mapper then FREES the image allocation
//     (freeAfterEntry), so everything that survives must be relocated before
//     we return.
//   - a2/a3 are always 0 (no registry path, no driver object).
//
// Flow:
//   1. validate the PE image at a1
//   2. allocate executable NonPagedPool (padded, never == image size)
//   3. copy the image, re-apply DIR64 relocs with delta = dst - base
//      (IAT slots point at ntoskrnl and need no adjustment)
//   4. stash state in g_devo (copied along; those slots carry no relocs)
//   5. wipe the copy's PE header (pool-scan MZ hardening)
//   6. PsCreateSystemThread into the copy; return STATUS_SUCCESS
// ---------------------------------------------------------------------------

extern void comms_thread(void* ctx);

NTSTATUS DevoEntry(PVOID a1, PVOID a2, PVOID a3)
{
    (void)a2; (void)a3;

    u8* base = (u8*)a1;
    if (!base) return 0xC0000001u;

    __try
    {
        if (*(u16*)base != 0x5A4D) return 0xC0000001u;
        u32 lfanew = *(u32*)(base + 0x3C);
        if ((u64)lfanew >= 0x400) return 0xC0000001u;
        u8* nt = base + lfanew;
        if (*(u32*)nt != 0x00004550u) return 0xC0000001u;
        if (*(u16*)(nt + 0x18) != 0x020B) return 0xC0000001u;   // PE32+

        u32 imageSize = *(u32*)(nt + 0x50);
        u32 entryRva  = *(u32*)(nt + 0x28);
        if (imageSize < 0x200 || imageSize > 0x400000 || !entryRva)
            return 0xC0000001u;

        // allocation: padded so pool size != image size (scan signature)
        u64 allocSize = (u64)imageSize + 0x1000 + (imageSize & 0xF00);
        u8* dst = (u8*)ExAllocatePoolWithTag(0 /* NonPagedPool = executable */,
                                             allocSize, 'zQmT');
        if (!dst) return 0xC000009Au;   // STATUS_INSUFFICIENT_RESOURCES

        dv_memcpy(dst, base, imageSize);
        dv_memset(dst + imageSize, 0, allocSize - imageSize);

        // relocations: delta = dst - base (image relocs were applied for base)
        // DataDirectory[5] (BASE_RELOC) = nt + 0x18 (optional hdr) + 0x70 + 5*8
        i64 delta = (i64)(dst - base);
        u32 relocRva = *(u32*)(nt + 0xB0);
        u32 relocSz  = *(u32*)(nt + 0xB4);
        if (relocRva && relocSz)
        {
            u8* blk = dst + relocRva;
            u8* end = blk + relocSz;
            while (blk + 8 <= end)
            {
                u32 pageRva  = *(u32*)(blk + 0);
                u32 blkSize  = *(u32*)(blk + 4);
                if (blkSize < 8 || (u64)pageRva + blkSize > imageSize) break;
                u16* items = (u16*)(blk + 8);
                u32 count = (blkSize - 8) / 2;
                for (u32 i = 0; i < count; i++)
                {
                    u16 it = items[i];
                    if ((it >> 12) == 10)   // IMAGE_REL_BASED_DIR64
                    {
                        u64 off = ((u64)pageRva + (it & 0xFFF));
                        if (off + 8 <= imageSize)
                            *(u64*)(dst + off) += (u64)delta;
                    }
                }
                blk += blkSize;
            }
        }

        // state (no reloc entries on these zero-initialized slots)
        g_devo.imageBase = dst;
        g_devo.imageSize = imageSize;
        g_devo.imageKernelBase = (u64)base;

        // thread entry in the COPY
        u64 threadRva = (u64)((u8*)comms_thread - base);
        void* threadAddr = dst + threadRva;

        // header wipe (after relocs; the copy's headers are never needed again)
        dv_memset(dst, 0, 0x40);

        HANDLE th = NULL;
        CLIENT_ID cid;
        dv_memset(&cid, 0, sizeof cid);
        NTSTATUS st = PsCreateSystemThread(&th, 0, NULL, NULL, &cid,
                                           (PKSTART_ROUTINE)threadAddr,
                                           (PVOID)dst);
        if (!NT_SUCCESS(st))
        {
            ExFreePool(dst);
            return 0xC0000001u;
        }
        g_devo.threadCid = (u64)cid.UniqueThread;
        ZwClose(th);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        return 0xC0000001u;
    }

    return 0;   // STATUS_SUCCESS
}
