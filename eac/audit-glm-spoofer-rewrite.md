# Second-opinion audit: spoofer-rewrite changes (GLM)

**Verdict: do not load this build on real hardware yet.** The rewritten shared IRP layer (`ChangeIoc`/`FinishIoc`) is now mechanically correct WDM — that part of the rewrite genuinely fixes S08 — but four new or surviving defects will crash, corrupt, or wedge the machine: a first-load NDIS GUID write that still uses bare `_disable()`/`_enable()` with no pointer validation (interrupts stay off forever if it faults → silent hang, no dump), a serial-length underflow that copies `(SIZE_T)-2` bytes into kernel pool, an integer-overflow hole in the new `IsPointerInSpan` that any admin process can turn into a BSOD with one crafted `DeviceIoControl`, and the `SendIoctl` timeout path that abandons a stack-resident `KEVENT`/`IO_STATUS_BLOCK` for a still-pending IRP.

The dominant pattern in this rewrite: **the fixes were applied to the respoof (re-spoof) copies of the NDIS walks and GUID writes, while the first-run copies — the code that actually executes at load — kept the old, unfixed code.** Several "fixed" findings from `audit-sol-code-review.md` are only fixed on one of the two duplicate paths.

**Scope.** Static review of `SKLib/SKLib-v/src/{ioctrlhook,diskspoof,nicspoof,volumespoof,spoof}.cpp`, `SKLib/SKLib-v/src/{ioctl.cpp,MemoryEx.cpp}`, the headers `SKLib-v-v/include/{ioctlhook,diskspoof,nicspoof,volumespoof,spoof,EPT}.h`, and the support layer they depend on (`SKLib/SKLib/src/{cpp,collector}.cpp`, `SKLib/SKLib/include/{VectorEx,spinlock,RandEx}.h`, `cpu.cpp`), plus the respoof trigger in `CheatDriver/src/comms.cpp:1685-1689`. Nothing was built, loaded, or executed. Severity: **HIGH** = will crash or corrupt when the stated path/condition occurs; **MEDIUM** = conditional crash/corruption; **LOW** = theoretical, latent, or diagnostic. Line numbers are from the files as read in this session.

---

## Answers to the CRITICAL QUESTIONS

### 1. ioctrlhook.cpp / ioctlhook.h — shared IRP interception layer

**(a) WDM completion contract — CORRECT.** This is the important positive result; the mechanics check out in both cases:

- The hook fires on execution of the hooked driver's dispatch function, so when `ChangeIoc` runs, `IoGetCurrentIrpStackLocation` is the *driver's own* stack slot (slot N). `IoSetCompletionRoutine` from the sender above writes that sender's completion into *our* slot; `ChangeIoc` overwrites it and saves it as `OldRoutine/OldContext/OldControl`. A driver may freely write `Control`/`CompletionRoutine`/`Context` in its own current stack location.
- **If the original dispatch forwards the IRP down** (`IoSkipCurrentIrpStackLocation`/`IoCopyCurrentIrpStackLocationToNext` + `IoCallDriver`): the unwind from the deepest completer checks each slot bottom-up. Slot N-1 (the original driver's own forward registration, untouched by us) fires first; then slot N — ours — fires. The saved sender registration is re-invoked by `FinishIoc` under its original conditions, so the chain above us is preserved exactly.
- **If the original dispatch completes the IRP itself**: the completer's own slot (N) is the first one the unwind checks, so our completion fires there too.
- The only cross-slot propagation of our `Control = 0xE0` is via `IoCopyCurrentIrpStackLocationToNext`, which copies up to (not including) `CompletionRoutine`/`Context`; a `Control` value with a NULL `CompletionRoutine` is inert, and any subsequent `IoSetCompletionRoutine` rewrites `Control` wholesale. Harmless.
- Stacked hooks (partmgr → disk → storahci) each touch only their own slot and chain through their saved `OldRoutine` correctly.

**(b) Status at completion — CORRECT.** `irp->IoStatus.Status` is final at completion-routine invocation time (it is exactly the status the sender would observe; any lower completion's status edits happened before us). `FinishIoc`'s replicate-the-invoke-conditions logic (`NT_SUCCESS` + `SL_INVOKE_ON_SUCCESS`, `!NT_SUCCESS` + `SL_INVOKE_ON_ERROR`, `irp->Cancel` + `SL_INVOKE_ON_CANCEL`) matches what the I/O manager itself evaluates, and because we call `OldRoutine` last and return its status, an `OldRoutine` that rewrites the status is still evaluated correctly by the next level up. The `irp->Cancel` read is unlocked (benign; the flag is stable at completion time).

**(c) Context leak — bounded, not "worse".** The `ExAllocatePool`'d context is freed exactly once, inside our completion, in every normal path. It leaks only if the IRP is never completed (which requires the original dispatch to violate its own dispatch contract — return without completing or forwarding — real drivers don't) or if the IRP is lost. No UAF on this layer. The one "worse" case: if a *lower* driver double-completes an IRP (a driver bug, but our hook makes it fatal), the second completion re-reads the already-freed context — `MmIsAddressValid` on freed nonpaged pool usually returns TRUE — and calls `OldRoutine` from garbage. See G23.

**(d) MDL mapping — LEGAL.** `MmGetSystemAddressForMdlSafe` is called from `ChangeIoc` at *dispatch* time (documented `<= DISPATCH_LEVEL`), not at completion. The returned system VA stays mapped while the MDL's pages are locked; the originator (I/O manager) does not unlock/cleanup until after the last completion returns up the stack, so the VA is valid for the whole completion chain. For I/O-manager-built IRPs the lower driver never unlocks the MDL. Residual edge: driver-built IRPs where a lower driver swaps/unlocks `MdlAddress` before completing.

**(e) Return values — CORRECT.** `STATUS_CONTINUE_COMPLETION` is numerically `STATUS_SUCCESS` and the completion machinery only distinguishes `STATUS_MORE_PROCESSING_REQUIRED`; returning CONTINUE when there is no `OldRoutine` reproduces exactly what an absent registration does (unwind continues). `PendingReturned → IoMarkIrpPending → return CONTINUE` is the canonical documented completion-routine pattern, and marking before invoking `OldRoutine` is the correct order (required if `OldRoutine` returns MORE_PROCESSING).

**What is actually broken in this layer:** `IsPointerInSpan`'s arithmetic (G03) and `ChangeIoc`'s SystemBuffer-first buffer selection (G12).

### 2. diskspoof.cpp

**(a) Spinlock around `Memory::WriteProtected` — the spinlock itself is fine; the contents are not.** `KeAcquireSpinLock` → DISPATCH, then `__readeflags`/CLI/WP-off/copy/restore is legal per se: the IF save/restore fix is correctly implemented, both restores are unconditional and outside the `__try`, and no other code path takes `diskSerialLock`, so there is no lock-order inversion or self-deadlock. The problems inside the lock are (i) `kMallocZero`/`kFree` (the `MmAllocatePagesForMdl` + `Collector` path, which takes the global non-IRQL-aware `garbageLock` and can unmap/free MDL pages) executed at completion IRQL **inside the spinlock** (G07), and (ii) the SEH cannot catch a page-in fault at DISPATCH and cannot roll back a partial copy — which is what makes the G02 underflow destructive instead of merely loud.

**(b) Completion IRQL vs spinlock — CORRECT.** Completions run at `<= DISPATCH` (storage completions typically arrive at DISPATCH from miniport DPCs); `KeAcquireSpinLock` at DISPATCH is legal. The RNG use is inside the lock, so `rnd` is serialized on this path.

**(c) The `STATUS_NOT_SUPPORTED` deny paths — LEGAL.** `DiskControlEx` *is* the dispatch routine at that moment (the EPT hook replaced the driver's dispatch); a dispatch routine completing the IRP itself and returning the same status is the normal WDM pattern. `ChangeIoc` was not installed for those IOCTLs, so the sender's completion registration in our slot is intact and fires normally during `IofCompleteRequest`; the originator's teardown (event signal, IOSB copy-back for buffered/direct, IRP free) runs in the completion path; kernel callers' own completions fire from our slot. No double completion is possible — the code either completes-and-returns or forwards, never both, and never touches the IRP again after completing. The caller of `ZwDeviceIoControlFile`-style requests simply sees `STATUS_NOT_SUPPORTED`. (Functional cost only: IDE/NVMe pass-through tools fail on every hooked driver, including the dump-stack drivers routed through `DiskControlEx`.)

**(d) Respoof walk guards — INCOMPLETE.** Both respoof device walks dereference `pDevice->NextDevice` in the loop condition without a null check on `pDevice` (`diskspoof.cpp:1101` and `1154` — a RaidPort driver object whose `DeviceObject` is NULL crashes instantly), and the first respoof walk (1101-1109) also lacks the `pDeviceHDD` null guard that its twin at 1158-1160 has. See G08. The walks are capped at 256 and the outer loop at 64, and the post-loop `pDevice->DeviceExtension` use is on a non-null last device. Note the `raidBuffer[16] = i + '0'` pattern is actually correct (`L"\Device\RaidPort0"` is 17 chars; index 16 is the digit, the NUL sits at 17); for `i > 9` the name becomes `\Device\RaidPort:` etc. and the lookup just fails.

**(e) `IsPointerInSpan` checks — two real defects.** The arithmetic has an integer-overflow hole (G03): `p + needed` wraps for pointers in the top `needed` bytes of the 64-bit space, so a user-supplied 64-bit pointer field (`SCSI_PASS_THROUGH_DIRECT.DataBuffer`, `SCSI_PASS_THROUGH_DIRECT_EX.DataOutBuffer`, `ATA_PASS_THROUGH_DIRECT.DataBuffer`) passes the check and is then dereferenced unguarded. And one check-after-deref survived: `StorageQueryPropertyIoc` reads `pSerial[12]` before span-checking `pSerial+12` (G11). TOCTOU between check and use is minimal (the data is kernel-written at completion time); the checks are otherwise sound, including the default `needed=8` uses.

### 3. nicspoof.cpp

**(a) `NsiControl` deny path — LEGAL and leak-free, but aimed at the wrong buffer.** Completing the IRP ourselves inside a dispatch hook is a normal dispatch-routine completion: the IRP was delivered to *our* dispatch slot, `ChangeIoc` was not installed, so the sender's registration fires during `IofCompleteRequest`, the I/O manager (or the kernel caller's completion) performs buffer copy-back and IRP teardown, and a `ZwDeviceIoControlFile` caller gets `STATUS_ACCESS_DENIED` in its `IO_STATUS_BLOCK` with its event signaled. No leak, no double completion. Correct as a *mechanism*.

**(b) `UserBuffer` read — WRONG BUFFER, but guarded.** `IOCTL_NSI_GETALLPARAM` (0x0012001B) decodes to `CTL_CODE(0x12, 6, METHOD_NEITHER, FILE_ANY_ACCESS)` — method bits 3. For METHOD_NEITHER the *input* lives at `ioc->Parameters.DeviceIoControl.Type3InputBuffer` and `irp->UserBuffer` is the **output**. So the code reads `params->Type` from the output buffer: for user-mode callers `UserBuffer` is a user VA, which `cpp::IsKernelAddress` rejects, so the deny almost never fires for the callers it was written for (EAC's NSI reads pass through untouched); for kernel callers it type-checks output bytes and can spuriously deny. The read itself is dispatch-time in the caller's context (legal timing), guarded by `MmIsAddressValid` + `IsKernelAddress`; the residual risk is the classic `MmIsAddressValid` TOCTOU on a paged kernel buffer at DISPATCH (small BSOD window). See G16.

**(c) `IocBufferReady(irp, request, 6)` — the minimum is right, the buffer is not.** For an OID MAC query the output *is* the 6-byte MAC — but `IOCTL_NDIS_QUERY_GLOBAL_STATS` is `METHOD_OUT_DIRECT` (as defined in `nicspoof.h:16-17`, matching the WDK), so `AssociatedIrp.SystemBuffer` holds the **4-byte OID input** and the output is the MDL. `ChangeIoc` prefers `SystemBuffer` whenever it is non-null, so `request.Buffer` is the OID input, never the MDL mapping. `NICIoc` then reads 6 bytes from (and writes 6 bytes into) a 4-byte input allocation — a 2-byte overread/overwrite that stays inside the pool block's 8-byte granularity (no corruption in practice), while the real MAC passes through the MDL output untouched: **the OID MAC spoof is functionally dead** and the vMACs table learns garbage "orig" MACs. See G12.

**(d) Filter-walk guards — NOT complete.** The respoof copies (lines 316-402, 408-490) are properly guarded (`pChainStart` cycle guard, source validated before every offset deref, 64 caps) — with one exception: line 336 (`*(PNDIS_IF_BLOCK*)(pMiniportBlock + ifBlockMiniportOffset)`) validates only the *base* `pMiniportBlock`, not `base + offset`, and `ifBlockMiniportOffset` (`offsets.MiniportIfBlock`, line 268) is the **one offset in the function without a `VALID_OFFSET` check**. The **first-run copies are not guarded at all**: line 595 reads `*(PNDIS_IF_BLOCK*)(pCurrentFilter + ifBlockOffset)` with no source validation (only the *result* is checked at 596 — the exact S06 pattern), the first-run GUID write (569-577) has no validation and bare CLI/STI, and the first-run inner walk still uses the broken `pLastFilter` guard (582-592) that processes exactly one filter per entry. See G01/G05/G14.

**(e) `TcpQueryIoc` — the cast is type-correct; the path is inert.** `IFEntry::if_physaddr` is an array member (`UCHAR if_physaddr[MAX_PHYSADDR_SIZE]`, `nicspoof.h:180`), so `IsPointerInSpan(IfEntry->if_physaddr, ...)` receives the address of a member inside the buffer — correct span usage, and `needed=6` fits. But `IOCTL_TCP_QUERY_INFORMATION_EX` is defined `METHOD_NEITHER` (`nicspoof.h:18-19`): no `SystemBuffer`, no `MdlAddress`, so `ChangeIoc` leaves `request.Buffer = NULL`, `IocBufferReady` fails, and the completion never rewrites anything. Safe, ineffective — the TCP query spoof does nothing (see G12).

### 4. volumespoof.cpp

**(a) The 76-byte span vs the write — CORRECT.** `FindFakeVolumeGUID` writes `VOLUME_GUID_MAX_LENGTH * 2` = 72 bytes (lines 41 and 64) and reads 4+72 bytes; the 76-byte span (`needed=76`) covers both with margin, and the `*(wchar_t*)(guidPtr - 2)` peek is in-bounds because `guidPtr = base + SymbolicLinkNameOffset + 22` with an unsigned offset. No off-by-one.

**(b) `MountUniqueIoc` — the 76-byte assumption is wrong for a variable-length field.** `MOUNTDEV_UNIQUE_ID` is `{USHORT UniqueIdLength; UCHAR UniqueId[1]}`. The span is checked against the whole output buffer's *capacity*, not the field's actual length, so a short unique ID inside a large caller buffer passes and receives a fixed 72-byte rewrite. Because the buffer is the METHOD_BUFFERED `SystemBuffer` sized to the caller's declared output capacity, the overwrite stays inside the allocation — it corrupts trailing in-buffer bytes (wrong data past `UniqueIdLength`, which mountmgr ignores) rather than pool. Still wrong; derive the span from `UniqueIdLength`. See G13.

### 5. MemoryEx.cpp — `WriteProtected`

**(a) `__readeflags()` — FINE.** Compiler intrinsic reading RFLAGS; IF is bit 9; the mask `(rflags & 0x200)` is correct. At DISPATCH, IF is normally set (raising IRQL does not clear IF), so the save/restore fires on the normal paths; arriving with IF clear (guarded region, VMX root) correctly suppresses both CLI and STI.

**(b) Fault-path restore ordering — CORRECT.** Both restores (`CPU::EnableWriteProtection(bEnableCET)` → CR0.WP back on + CET back on, then `if (bIfWasSet) CPU::EnableInterrupts()`) sit *after* the `__try/__except` block and are unconditional; an exception inside the copy is swallowed and control reaches the restores. The S12 IF/WP-restore bug is genuinely fixed here. Remaining caveats (G21): a fault that needs paging at DISPATCH (completion context) bugchecks before SEH can run; a partial `memcpy` before the fault is not rolled back (this is what makes G02 corrupt ~4KB instead of nothing); a second fault during exception dispatch is a double fault.

**The critical note:** the first-run NDIS walk never calls `WriteProtected` — it kept bare `_disable()/rnd.bytes/_enable()` (G01). That is where an IF leak actually survives in this build.

### 6. ioctl.cpp — `SendIoctl`

**(a) Timeout path — YES, this is a deferred use-after-free of the stack.** The comment's claim that "no-buffer calls (the UPDATE_PROPERTIES fire-and-forget) are safe to leave; the completion will set the event whenever it lands" is wrong: `Event` and `StatusBlock` live on `SendIoctl`'s **stack** regardless of whether the request has buffers. `IoBuildDeviceIoControlRequest` ties the IRP to them (`UserEvent`, `UserIosb`); when the abandoned IRP eventually completes, the originator-side completion does `KeSetEvent(UserEvent)` and `*UserIosb = IoStatus` — writes into a dead, reused stack frame — and `KeSetEvent` on memory that no longer contains a dispatch header traverses whatever now lives there. Deferred corruption/BSOD with no obvious cause. See G04.

**(b) Buffer-freeing callers — no active path.** `PrintAndSaveSerialATA` (`kFree(apte)` at diskspoof.cpp:888) and `PrintAndSaveSerialQueryStorageProperty` both call `SendIoctl` with buffers and free them after return — but both call sites are commented out (`diskspoof.cpp:977-978`); the only live caller is `DisableFailurePrediction`'s bufferless `IOCTL_DISK_UPDATE_PROPERTIES`. The pattern is latent in dead code only.

### 7. spoof.cpp — module gating

**COMPLETE.** Every stage in `SpoofAll` is wrapped in `#if SPOOF_ENABLE_*` matching its `#define`; `smbios` and `tpm` remain ungated by design (per the header comment); grep across the tree shows **zero** remaining references to `SPOOF_DISABLE_HOT_PATH_MODULES` and no other consumers of the new defines — nothing else calls the gated modules' `Spoof` entry points. Two notes (G23): `TestLoader/loader.cpp:351` calls `spoofer::SpoofAll()` directly, bypassing `SafeSpoofAll`'s SEH (test harness only); and the runtime respoof (`INST_SPOOF`, `comms.cpp:1685-1689`) still has no passive-level/IRQL admission gate, so a respoof can be triggered from a non-passive comms context (the C05 class), where the PASSIVE-only walks and `IoGetDeviceObjectPointer` calls become IRQL violations.

---

## Findings

### G01 — HIGH: first-run NDIS GUID write is still bare CLI/STI with an unvalidated pointer (the S06/S12 fix landed only in the respoof copy)

**File:** `nicspoof.cpp:538-613`, specifically **569-577**.

```c
GUID* pGuid = (PGUID)(pMiniportBlock + ifInterfaceGuid);
if (pGuid) {
    _disable();
    rnd.bytes((char*)&pGuid->Data2, sizeof(pGuid->Data2));
    rnd.bytes((char*)&pGuid->Data3, sizeof(pGuid->Data3));
    _enable();
}
```

**What it does:** computes `pGuid` from a registry offset applied to a privately-walked `NDIS_MINIPORT_BLOCK`, checks only non-null (always true), disables interrupts, and writes 4 bytes at `pGuid+4`/`pGuid+8` with no validity check, no SEH, and unconditional `_enable()`.

**Crash mechanism, two outcomes:**
1. `pGuid` lands on mapped-but-wrong memory (offset drift on any Windows build differing from the offset table): the 4 bytes are written silently into whatever kernel structure follows — NDIS miniport state corruption, delayed crash. No fault, no log.
2. `pGuid` is unmapped: the write faults. The *only* handler on the stack is `SafeSpoofAll`'s `__except` (spoof.cpp:30-37), which swallows the fault and "continues with partial spoof" — but the exception unwinds **past line 576's `_enable()`**. Interrupts remain disabled on that CPU forever: no timer interrupt, no DPCs, no scheduling. The machine wedges with no bugcheck and no dump — exactly the reported 18:44/20:53 hard-hang signature. This is also the one path where the outer SEH armor actively converts a soft fault into a silent hang.

The respoof branch (lines 349-360 and 437-448) got the fixed version (validate `pGuid`, build a local `GUID`, `Memory::WriteProtected`). The first-run branch — the code that runs at load, on every machine, before any respoof — kept the old code. Same story at line 595 (see G05).

**Fix:** delete the first-run copy of the walk and share one implementation with the respoof branch: `if (MmIsAddressValid((PVOID)(pMiniportBlock + ifInterfaceGuid)))` (check the *address of the field*, not just the base), generate into a local `GUID`, then `Memory::WriteProtected(&pGuid->Data2, &newGuid.Data2, sizeof(Data2)+sizeof(Data3)+sizeof(Data4))`. Never use bare `_disable()/_enable()` anywhere in this file.

### G02 — HIGH: `FindFakeDiskSerial` length underflow writes ~4KB of garbage into kernel pool

**File:** `diskspoof.cpp:86-99`, specifically **99** (and the entry conditions at 65-66, 83-87).

**What it does:** when called with `bCappedString = false`, `serialLen = (int)strnlen(pOriginal, DISK_SERIAL_MAX_LENGTH)`. The first-seen path then runs:

```c
rnd.random_shuffle_ignore_chars(data.spoofed + 2, serialLen - 2, ...); // int: negative -> loop skips, safe
...
Memory::WriteProtected(pOriginal + 2, data.spoofed + 2, serialLen - 2); // SIZE_T: (int)-2 -> 0xFFFFFFFFFFFFFFFE
```

**Crash/corruption mechanism:** `serialLen` can legitimately be 0 or 1 — an empty serial slot, or (more likely) `pDeviceHDD->pHDDSerial` read through the *guessed* private `HDD_EXTENSION` layout (diskspoof.h:574-581, drift-prone) pointing at a short or empty string; note line 65-66 increments `pOriginal` past a leading NUL *before* the `strnlen`, making the empty case easier to hit. `serialLen - 2` passed as `SIZE_T` becomes `0xFFFFFFFFFFFFFFFE`, so `RtlCopyMemory` copies until it faults. `src` is a `kMallocZero(serialLen+1)` allocation — `kMalloc` maps whole MDL pages (cpp.cpp:69-93), so the source reads valid mapped garbage for ~4094 bytes before hitting the unmapped next VA. The destination is `pOriginal+2` — the IOCTL `SystemBuffer`, an MDL-mapped user page, or a device extension. `WriteProtected`'s `__except` catches the eventual fault, but **~4KB of adjacent kernel pool has already been overwritten with random bytes**; the corruption surfaces later as pool-header bugchecks (0xC2/0x19B/0x1E) on the next free of neighboring blocks, with no connection to the spoofer in the stack trace. Side effect even when it doesn't fault long: a zero-length entry (`sz == 0`) is appended, and `memcmp(orig, pOriginal, 0) == 0` matches every future serial, silently disabling the spoof.

**Callers that reach it:** the first-run HDD-region walk (`diskspoof.cpp:1277`) and the respoof walk (`1160`) both pass `bCappedString = !cpp::isalnumstr(...)` — false (i.e. the `strnlen` path) precisely when the serial *is* alphanumeric, which is the common case.

**Fix:** clamp before use: `if (serialLen < 2) { /* treat as capped or skip */ }`, and make every length computation use `size_t` with explicit `min`-clamping; also bound `strnlen`'s read by validating the full 20-byte span (`MmIsAddressValid` on `pOriginal` and `pOriginal+19`), and re-check after the `pOriginal++` at line 65-66.

### G03 — HIGH: `IsPointerInSpan` integer overflow — user-triggerable BSOD via pass-through pointer fields (NEW)

**File:** `ioctlhook.h:50-54`; reachable from `diskspoof.cpp:427-434` (`ScsiMiniportIdentifyThroughDirectIoc`), `463-470` (`...DirectExIoc`), and most directly `656-666` (`AtaPassDirectIoc`, the `memcpy` at **664**).

```c
__forceinline BOOLEAN IsPointerInSpan(const void* ptr, const void* base, SIZE_T span, SIZE_T needed = 8)
{
    DWORD64 p = (DWORD64)ptr, b = (DWORD64)base;
    return p >= b && (p + needed) <= (b + span);
}
```

**What it does:** `p + needed` wraps modulo 2^64 for any `p` in the top `needed` bytes of the address space. Such a `p` satisfies `p >= b` (kernel bases are far below 2^64) and `p + needed` (a tiny wrapped value) `<= b + span` — **the span check passes for e.g. `p = 0xFFFFFFFFFFFFFE00` with `needed = 512`.**

**Crash mechanism:** the DIRECT pass-through layouts take a caller-supplied 64-bit pointer field straight from the request: `SCSI_PASS_THROUGH_DIRECT.DataBuffer`, `SCSI_PASS_THROUGH_DIRECT_EX.DataOutBuffer`, `ATA_PASS_THROUGH_DIRECT.DataBuffer`. These IOCTLs are `METHOD_BUFFERED`, so the field is copied into the `SystemBuffer` verbatim — **fully user-controlled**. Concrete trigger via `IOCTL_ATA_PASS_THROUGH_DIRECT`: a user-mode process (any admin tool, or an anticheat probe — the exact traffic this hook targets) opens `\\.\PhysicalDrive0` and sends a request with `DataBuffer = 0xFFFFFFFFFFFFFE00` and a modest output capacity. At completion, `IocBufferReady` passes (status success, `Information` = struct size), `pte->Length < request.BufferLength` passes, `IsPointerInSpan(pDeviceData, ..., sizeof(IDENTIFY_DEVICE_DATA))` **passes via the wrap**, `FindFakeDiskSerial` safely bails on `MmIsAddressValid` — and then line 664's `memcpy(serialBuf, pDeviceData->CurrentMediaSerialNumber, 30)` reads at `0xFFFFFFFFFFFFFEC0`-ish: unmapped supervisor address → page fault (or #GP for non-canonical variants) at DISPATCH in a completion body with **no SEH** → BSOD 0x50. The same unguarded `RtlCopyMemory(..., nvmeIdentify->SerialNumber, 20)` exists at 432/468 behind the same wrapped check (gated additionally by their `Information` minimums).

**Fix:** make the arithmetic wrap-proof: `return (p >= b) && (p - b <= span) && (needed <= span - (p - b));` (subtraction only, all terms bounded). Apply the same style to any hand-rolled span check. Then consider `ProbeForRead`-style validation is not needed here because these fields are kernel copies — the subtraction fix alone closes the hole.

### G04 — HIGH: `SendIoctl` timeout abandons a stack-resident event/IOSB tied to a still-pending IRP

**File:** `ioctl.cpp:202-251`, specifically **226-242**.

**What it does:** on `STATUS_PENDING` it waits at most 30s; on `STATUS_TIMEOUT` it returns immediately while the IRP is still pending — with `Event` and `StatusBlock` living on `SendIoctl`'s stack frame. The in-code comment asserts no-buffer calls are safe to abandon.

**Crash mechanism:** the assertion is false. `IoBuildDeviceIoControlRequest` recorded `&Event` as `Irp->UserEvent` and `&StatusBlock` as `Irp->UserIosb`; nothing about "no buffers" changes that. When the wedged IOCTL eventually completes (a stalled disk that recovers, a driver that completes on device removal, or the crash-dump path finishing an I/O that was stuck behind our own `DisableFailurePrediction` hook), the originator-side completion executes `KeSetEvent(UserEvent)` and `*UserIosb = ...` — **writes into a dead, reused stack frame**, and `KeSetEvent` interprets whatever bytes now occupy that memory as a dispatcher header (including the wait-entry list). Result: memory corruption wherever the stack was reused, or a bugcheck inside `KeSetEvent`'s waiter traversal — minutes to hours after the timeout, with no causal stack trace. The one live caller (`IOCTL_DISK_UPDATE_PROPERTIES` from `DisableFailurePrediction`) is precisely the request most likely to hit a 30s stall on a failing device.

**Fix:** on timeout, do not return with the IRP alive and stack-tied state. Either (a) `IoCancelIrp(Irp)` and continue waiting for the completion (bounded by cancellation semantics — the completion is then guaranteed before return), or (b) allocate the event/IOSB in a nonpaged, heap-owned context that the IRP's completion consumes, so abandonment leaks only the context. Document that callers must not free buffers on `STATUS_TIMEOUT` (currently only dead code does).

### G05 — MEDIUM: first-run NDIS walk still has the unguarded `ifBlockOffset` read and the broken `pLastFilter` guard (S06 unfixed on the load path)

**File:** `nicspoof.cpp:581-609`, specifically **595** and **582-592**.

**What it does:** line 595 `pNdisIfBlock = *(PNDIS_IF_BLOCK*)(pCurrentFilter + ifBlockOffset);` performs the read **before** any validation, then checks `MmIsAddressValid(pNdisIfBlock)` on the *result* — the exact read-then-validate pattern S06 called out (a drifted `ifBlockOffset` puts `pCurrentFilter + offset` on an unmapped page; the read itself faults). The walk's cycle guard `pFilter != pLastFilter` with `pLastFilter` assigned the just-read *next* pointer each iteration (line 592) fails on the first comparison — the loop processes exactly one filter block per `filterList` entry, so the "256-bound walk" mostly doesn't walk. The respoof copies (384-391, 472-479) have the corrected source-guard + `pChainStart` pattern.

**Crash mechanism:** offset drift on a mismatched Windows build → invalid kernel read during `nics::Spoof` at load. `SafeSpoofAll`'s `__except` softens the flat-invalid case (module skipped, "partial spoof" reported as success), so this is MEDIUM rather than HIGH — but combined with G01 the first-run region is still the old code.

**Fix:** replace the whole first-run region with a call to the same (fixed) walk function used by the respoof branch. One implementation, both callers.

### G06 — MEDIUM: respoof walks the stale cached `devices[]` against a freshly refreshed `diskCount` (S02 class, remaining)

**File:** `diskspoof.cpp:1053` (count refresh on every call), `1002-1036` (`DisableFailurePrediction` walks `i < diskCount` over `devices[]`), `1188` (respoof calls it).

**What it does:** `IoEnumerateDeviceObjectList(pDiskObj, 0, 0, &diskCount)` runs *before* the `if (!devices)` branch, so on every respoof `diskCount` reflects the *current* device count while `devices` still points at the first run's allocation (sized and zero-filled for the *original* count, with references held).

**Crash mechanism:** a disk hot-plug between spoof and respoof (USB storage, VHD attach, iSCSI) makes `diskCount` exceed the array's true extent. The overread runs past the zeroed region into the `kMalloc`'d MDL pages' residue — `MmAllocatePagesForMdl` pages are **not** zeroed, only the first `count*8` bytes were. Garbage "device pointers" that pass `MmIsAddressValid` then flow into `MmIsAddressValid(device->DriverObject)`, `EPT::HookExec(pDrvObj->MajorFunction[...])` and `IOCTL::SendIoctl(device, ...)` — an EPT hook installed on an arbitrary garbage code pointer, or an IRP built for a garbage device object. Crossing into the next unmapped page yields a soft SEH fault instead.

**Fix:** cache count and array together (re-enumerate transactionally on respoof, or store the allocated capacity and clamp `i < min(diskCount, capacity)`), and release/re-acquire the enumeration references coherently.

### G07 — MEDIUM: the spoofer's allocator/collector/container locking is not IRQL-aware — DPC-preemption deadlock reachable from the new completion hooks

**Files:** `diskspoof.cpp:88-104` (`kMallocZero`/`kFree` inside `diskSerialLock`), `nicspoof.cpp:40-55` (`vMACs->Append` from completions, no lock, no cap), `cpp.cpp:63-101, 234-242` (`kMalloc`/`kFree` → `MmAllocatePagesForMdl`/`MmMapLockedPagesSpecifyCache`/`MmProtectMdlSystemAddress` + `Collector::Add/Clean`), `collector.cpp:4, 21-23` (global `Spinlock garbageLock`), `spinlock.h:28-31` (`InterlockedCompareExchange` spin, **no IRQL raise, no preemption control**), `VectorEx.h:141-160` (vector's internal lock, same class; growth does `kMalloc`/`memcpy`/`kFree` while holding it).

**What it does:** the completion hooks now execute the first-seen spoof paths at completion IRQL (typically DISPATCH, from miniport DPCs). Those paths allocate (`FindFakeDiskSerial`'s `kMallocZero` under the new KSPIN_LOCK; `FindFakeNicMac`'s `kMallocZero`; vector growth) and free (`kFree` → `MmUnmapLockedPages` + `MmFreePagesFromMdl` in `Collector::FreeMemory`). Every one of these goes through the global `garbageLock` and the per-vector `Spinlock`, neither of which raises IRQL.

**Deadlock mechanism (the concrete one):** a thread at PASSIVE inside `kMalloc` holds `garbageLock` (page allocation + mapping + protect is not instant). A storage/NIC DPC preempts it *on the same CPU*, the hooked completion runs at DISPATCH, takes the first-seen path, calls `kMalloc` → `Collector::Add` → `garbageLock.Lock()` → spins forever at DISPATCH on a lock whose owner it preempted. The owner can never run. DPC watchdog bugcheck (0x109) or a hard hang. This is C09's finding, unchanged in the support layer, but the rewritten hooks make it *reachable* during normal boot I/O — and `DisableFailurePrediction` deliberately fires `IOCTL_DISK_UPDATE_PROPERTIES` at every disk immediately after hooking, guaranteeing completion traffic concurrent with the init thread's own allocations. Secondary hazards in the same bucket: `MmProtectMdlSystemAddress`/`MmUnmapLockedPages` on the completion path are not documented DISPATCH-safe in all builds, and `Collector::Clean(p)` (kFree) iterates the list **without** `garbageLock` while `Add`/`Remove` mutate it under the lock — a list race when a completion frees while another CPU adds.

**Fix:** for anything reachable from a completion: pre-allocate at init (the 64-entry caps already exist — grow only at PASSIVE under the real lock), or switch the containers/collector to `EX_PUSH_LOCK`/`KSPIN_LOCK` with IRQL raising, and never call the MDL-based `kMalloc`/`kFree` at DISPATCH. `ExAllocatePool2`-based nonpaged storage would remove both the IRQL and the lock hazards for completion-path allocations.

### G08 — MEDIUM: respoof device walks missing null guards their twins have

**File:** `diskspoof.cpp:1101` and **1154** (`for (...; pDevice->NextDevice != NULL && devIter < 256; ...)` — no `pDevice &&`), **1105-1106** (`pDeviceHDD->pHDDSerial` — no `pDeviceHDD &&`, unlike 1158-1160).

**Crash mechanism:** `pDevice = pDriver->DeviceObject` is NULL for a driver object with no devices (a RaidPort driver instance whose devices were removed) → `pDevice->NextDevice` is a null-field dereference → BSOD on respoof. Likewise `DeviceExtension` NULL → `pDeviceHDD->pHDDSerial` faults. The first-run HDD-region walk (1271, 1276) has both guards — the respoof copies were missed.

**Fix:** copy the guard pattern from 1271/1276 into both respoof walks: `for (...; pDevice && pDevice->NextDevice != NULL ...)` and `if (pDeviceHDD && pDeviceHDD->pHDDSerial)`.

### G09 — MEDIUM: `\Device\Tcp` setup dereferences `GetDevice`'s result without a null check (S07, still present)

**File:** `nicspoof.cpp:670-671`.

```c
pDeviceObj = IOCTL::GetDevice("\\Device\\Tcp");
pDrivObj = pDeviceObj->DriverObject;   // NULL if \Device\Tcp is absent
```

**Crash mechanism:** `GetDevice` returns NULL whenever `IoGetDeviceObjectPointer` fails (TCP/IP stack not loaded or failed to start, driver-load ordering, `ndis`-only configuration). `pDeviceObj->DriverObject` then reads at a small offset from NULL → BSOD during `nics::Spoof` at load. The prior audit called this out as part of S07; the rewrite did not add the check (the neighboring `ndiswan`/`nsi` blocks do check `pDeviceObj`).

**Fix:** `if (!pDeviceObj) { DbgMsg(...); } else { ...hook... }` — same shape as the `ndiswan` region, and skip the `ObDereferenceObject(pDeviceObj)` accordingly (see G10).

### G10 — MEDIUM: `IoGetDeviceObjectPointer` results are over-dereferenced (device object) and the file-object reference is leaked in the `GetDevice` path

**Files:** `diskspoof.cpp:1130-1131, 1184-1185, 1284-1285` (respoof/first-run RaidPort walks: `ObDereferenceObject(pObject); ObDereferenceObject(pFileObj);`), `nicspoof.cpp:634, 659, 681` (`ObDereferenceObject(pDeviceObj)` on `GetDevice` results), `ioctl.cpp:140-147` (`GetDevice` never returns the file object, so its reference is never released).

**Crash mechanism:** the documented contract is that `IoGetDeviceObjectPointer` returns a device pointer whose lifetime is pinned by the **file object** reference; the caller must `ObDereferenceObject` *only the file object*. Here (a) the disk walks dereference **both** the device and the file, and (b) `GetDevice` discards the file object entirely while `nicspoof` derefs the bare device. Each iteration/call therefore performs a device-object `ObDereferenceObject` for a reference that was never acquired by this code. On the long-lived `\Device\Tcp`/`\Device\Nsi`/`\Device\RaidPort*` objects a single over-release is absorbed, but the respoof loops repeat it up to 64 times per call and `INST_SPOOF` can be repeated indefinitely — cumulative over-release ends in a premature device-object teardown (use-after-free on a live device stack) rather than a clean failure. This is the S02/S07 over-release class; removing `SendIoctl`'s deref (the actual fix) did not touch these.

**Fix:** in every `IoGetDeviceObjectPointer` site, keep exactly one `ObDereferenceObject(pFileObj)` and delete the device deref. Change `GetDevice` to return both objects (or release the file reference itself) and drop `ObDereferenceObject(pDeviceObj)` at its call sites.

### G11 — MEDIUM: `StorageQueryPropertyIoc` dereferences before the span check

**File:** `diskspoof.cpp:587-588`.

```c
if (pSerial[12] && IsPointerInSpan(pSerial + 12, request.Buffer, request.BufferLength, 20)) {
```

**What it does:** `pSerial = (char*)ptdd + ptdd->ProtocolSpecificData.ProtocolDataOffset` — an offset field read out of the completed descriptor. `pSerial[12]` is read **before** the span check validates `pSerial+12` (the check even exists one token later).

**Crash mechanism:** a malformed/short protocol-specific response whose `ProtocolDataOffset` exceeds the buffer puts `pSerial` outside the mapping; the pre-check read faults at DISPATCH with no SEH in the completion body. In practice the field is driver-written, so this is conditional — but the guard is written backwards and costs nothing to fix.

**Fix:** `if (IsPointerInSpan(pSerial + 12, request.Buffer, request.BufferLength, 20) && pSerial[12])`.

### G12 — MEDIUM: `ChangeIoc` picks `SystemBuffer` first, which is the *input* buffer for `METHOD_OUT_DIRECT`/`METHOD_NEITHER` IOCTLs — the NIC OID spoof rewrites the wrong buffer and the TCP path is inert

**Files:** `ioctrlhook.cpp:28-33`; consequences in `nicspoof.cpp:73-90` (NICIoc) and `182-198` (TcpQueryIoc); methods defined at `nicspoof.h:16-19`.

**What it does:** `request->Buffer = irp->AssociatedIrp.SystemBuffer;` and only falls back to the MDL when `SystemBuffer` is NULL. For `METHOD_BUFFERED` (all the disk IOCTLs) this is correct. For `METHOD_OUT_DIRECT` (`IOCTL_NDIS_QUERY_GLOBAL_STATS`) the `SystemBuffer` is the **input** (the 4-byte OID) and the output is the MDL — so `request.Buffer` is the input. For `METHOD_NEITHER` (`IOCTL_TCP_QUERY_INFORMATION_EX`, and `IOCTL_NSI_GETALLPARAM` per its 0x12001B encoding) there is neither — `request.Buffer` stays NULL.

**Mechanism:** `NICIoc` passes `IocBufferReady(…, 6)` (Information is the 6 output bytes, BufferLength is the caller's output capacity) and then reads/writes 6 bytes at the 4-byte OID input: a 2-byte overread/overwrite that stays within the pool block's allocation granularity (no corruption in practice), while the **real MAC in the MDL output is never touched — the OID MAC spoof does nothing**, and the vMACs table fills with garbage "orig" MACs (feeding G15's unbounded growth, since the garbage never matches real queries). `TcpQueryIoc` never fires at all (Buffer NULL). The in-code comment ("ChangeIoc already mapped MdlAddress into request.Buffer") states the opposite of what the code does.

**Fix:** in `ChangeIoc`, select the buffer by the IOCTL's method bits (`ioc->Parameters.DeviceIoControl.IoControlCode & 3`): `METHOD_BUFFERED` → SystemBuffer; `METHOD_IN/OUT_DIRECT` → prefer `MmGetSystemAddressForMdlSafe(MdlAddress)` for the *output* rewrite (the SystemBuffer is the input); `METHOD_NEITHER` → do not install a completion rewrite at all (or capture `Type3InputBuffer`/`UserBuffer` only if the hook runs in the caller's context and can complete synchronously — it can't in general). Until then, treat the NIC OID and TCP query rewrites as non-functional, not as a serial/MAC leak fix.

### G13 — MEDIUM: `MountUniqueIoc` rewrites a fixed 72 bytes over a variable-length `UniqueId` (S13 partially fixed)

**File:** `volumespoof.cpp:101-118`, write at `FindFakeVolumeGUID` (41, 64).

**What it does:** span-checks `point->UniqueId` for 76 bytes against the whole output buffer's capacity, then `FindFakeVolumeGUID` writes `VOLUME_GUID_MAX_LENGTH * 2` = 72 bytes over a field whose true length is `point->UniqueIdLength` (could be 8, 20, …).

**Mechanism:** because the span uses the caller's output *capacity* (and the SystemBuffer is sized to it), the write stays inside the allocation — so this corrupts trailing in-buffer bytes past the actual unique id (mountmgr reads only `UniqueIdLength`, so the response is merely wrong) rather than pool. Still incorrect, and if any future caller sizes the output buffer tightly to the unique id, it becomes a pool overwrite.

**Fix:** compute `len = min(point->UniqueIdLength, (USHORT)(request.BufferLength - offsetof(MOUNTDEV_UNIQUE_ID, UniqueId)))` and gate both the span check and the rewrite on `len` (the GUID-string spoof only makes sense when the unique id actually holds a `{...}` string — check the first two wchars before rewriting).

### G14 — MEDIUM: respoof walk's miniport→if-block read validates the base, not the read address; `MiniportIfBlock` is the one offset never validated

**File:** `nicspoof.cpp:268` (`DWORD64 ifBlockMiniportOffset = offsets.MiniportBlockIfBlock;` — no `VALID_OFFSET` check, unlike the nine surrounding offsets), **335-336** (`MmIsAddressValid((PVOID)pMiniportBlock)` then `*(PNDIS_IF_BLOCK*)(pMiniportBlock + ifBlockMiniportOffset)` — the deref address is never checked).

**Crash mechanism:** a drifted/garbage `MiniportIfBlock` value puts `base + offset` on an unmapped page; the read faults during respoof (PASSIVE, `SafeSpoofAll`-softened, but the module then misbehaves and the walk's subsequent `FindFakeNicMacReset` targets garbage). Combined with the list-head being read once at function entry (line 242, itself an unguarded read of `pNdisBase + ndisFilterBlockOffset` from ndis.sys `.data`), respoof runs against hours-stale list state — the S06 "recycled memory" class.

**Fix:** add the missing `VALID_OFFSET(ifBlockMiniportOffset)` check; validate `(PVOID)(pMiniportBlock + ifBlockMiniportOffset)` before the read, exactly as the other offset reads in the same walk already do.

### G15 — MEDIUM: `vMACs` grows without bound from completion context (feeding G07's IRQL/lock hazards)

**File:** `nicspoof.cpp:40-55` (`FindFakeNicMac` appends with no entry cap and no lock), vector growth at `VectorEx.h:141-160`.

**Mechanism:** unlike `vDiskSerials` (capped at 64 with a real KSPIN_LOCK), `vMACs` has neither. Between the two addresses per interface in the init walks and the garbage MACs learned from G12's wrong-buffer reads (which never match a real query and therefore keep appending), the vector passes its `reserve(64)`-derived capacity (68 entries) and starts growing **inside completion routines** — `kMalloc` + `memcpy` + `kFree` of the old array at DISPATCH while holding the vector's non-IRQL-aware lock, with the old buffer possibly still referenced by a concurrent reader. Growth at completion IRQL plus the lock class is G07; the missing cap is what makes it reachable.

**Fix:** cap `vMACs` (and `vGUIDs`/`vWWNs`/`vIEEEs`/`vVolGUIDs`, which are also uncapped and appended from completions) at the reserved capacity; on overflow, log and skip. Pre-size to the cap and never grow at completion IRQL.

### G16 — LOW: `NsiControl` deny logic reads the output buffer as the input (ineffective) with a small TOCTOU window

**File:** `nicspoof.cpp:156-159`.

**Mechanism:** per (3b), the input for the METHOD_NEITHER NSI IOCTL is at `Type3InputBuffer`, not `UserBuffer`; `IsKernelAddress` additionally excludes all user-mode callers, so the NSI_GET_IP_NET_TABLE deny effectively never fires for the user-mode queries it targets, and can misfire on kernel callers whose output bytes happen to contain 11 at +0x18. Crash risk is limited to the `MmIsAddressValid`-then-read race on a paged kernel buffer at DISPATCH. Read `ioc->Parameters.DeviceIoControl.Type3InputBuffer` instead (same guards), or drop the deny.

### G17 — LOW: `MountPointsIoc` entry-array walk not bounded by the completed size

**File:** `volumespoof.cpp:85-92`.

**Mechanism:** `count = min(points->NumberOfMountPoints, 64)` but the loop reads `points->MountPoints[i].SymbolicLinkNameOffset` for every i without checking that the entry array fits in `Information`/`BufferLength`. Mountmgr writes a truthful count, so this is a defensive gap (a truncated/corrupt response walks ~1.2KB past the completed data — usually still inside the pool page). Bound the loop by `(Information - offsetof(MOUNTMGR_MOUNT_POINTS, MountPoints)) / sizeof(MOUNTMGR_MOUNT_POINT)`.

### G18 — LOW: `sizeof(PIDENTIFY_DEVICE_DATA)` (pointer size, 8) used where the 512-byte struct size is meant (S04, remaining)

**File:** `diskspoof.cpp:608, 655`.

**Mechanism:** the equality/capacity comparisons use 8 instead of `sizeof(IDENTIFY_DEVICE_DATA)`, so the identify-buffer branch of `AtaPassIoc`/`AtaPassDirectIoc` never matches a real 40+512-byte request and the ATA identify spoof falls through to the SMART_LOG branch (which is span-guarded, so no crash — the spoof just misses). Replace both with `sizeof(IDENTIFY_DEVICE_DATA)`.

### G19 — LOW: respoof leaks the old `serial.spoofed` buffer and relies on an undocumented invariant for iteration safety

**File:** `diskspoof.cpp:1134-1140`.

**Mechanism:** `serial.spoofed = kMallocZero(...)` overwrites the pointer without freeing the previous allocation — a per-entry leak on every respoof (unbounded with repeated `INST_SPOOF`). The unlocked iteration is currently safe only because the 64-entry cap sits below the reserve(64)→68 capacity so the vector never reallocates; if either constant changes, the range-for becomes a use-after-free read against a completion-time realloc. Take `diskSerialLock` around the loop and free the old buffer.

### G20 — LOW: unmatched-device dispatch paths return without completing or forwarding the IRP (S05 class)

**Files:** `nicspoof.cpp:133` (`NICControl` returns `STATUS_SUCCESS` for unmatched drivers), `nicspoof.cpp:176` (`NsiControl`), `diskspoof.cpp:713` (`DiskControlEx` returns `STATUS_NOT_IMPLEMENTED` when the original pointer is invalid), `diskspoof.cpp:815` (`DiskControl` with an empty hook table).

**Mechanism:** a dispatch routine that neither completes nor forwards leaves the request ownerless — a synchronous caller hangs forever and the IRP/context leak. Mostly unreachable in practice (the hook only runs for drivers whose `MajorFunction` it replaced, so the loop matches), which is why this is LOW — but the failure mode when reached is a hang, not an error. Complete the IRP with an error status in these fall-throughs.

### G21 — LOW: `WriteProtected`'s SEH armor is weaker than advertised at completion IRQL

**File:** `MemoryEx.cpp:448-470`.

**Mechanism:** the S12 fix itself (IF save/restore, WP/CET restore ordering) is correct — see (5a)/(5b). What remains: (i) a fault on a *paged-out* destination at DISPATCH (completion context) bugchecks during the page-fault path before the frame handler can run — the "bad dst fails soft" property only holds for flat-invalid addresses or PASSIVE callers; (ii) a partial `memcpy` before the fault is not rolled back (this is the amplifier for G02); (iii) a second fault during exception dispatch is a double fault. Not separately actionable beyond fixing G02 and not calling it at DISPATCH with paged targets.

### G22 — LOW: completion-context lifetime edge cases in `ChangeIoc`

**File:** `ioctrlhook.cpp:21-42`.

**Mechanism:** (i) the `IOC_REQUEST` leaks if the original dispatch returns without completing the IRP (a dispatch-contract violation by the original driver — bounded, one small allocation per lost IRP); (ii) if a lower driver double-completes, the second unwind reads the freed context (`MmIsAddressValid` on freed nonpaged pool usually returns TRUE) and calls `OldRoutine` from garbage — a driver bug elsewhere, made fatal here. Optionally stamp the context with a magic and a self-clearing flag, and bail to `STATUS_CONTINUE_COMPLETION` if the magic doesn't match.

### G23 — LOW: gating and entry-point notes

**Files:** `spoof.cpp:28-39`; `comms.cpp:1685-1689`; `TestLoader/loader.cpp:351`.

**Mechanism:** the module gating itself is complete (see answer 7). Residual: `SafeSpoofAll` converts a mid-chain fault into `STATUS_SUCCESS` ("continuing with partial spoof") — combined with G01 that swallow is precisely what leaves interrupts disabled while reporting success; the `INST_SPOOF` respoof path has no passive-level gate (C05), so the respoof walks (which call `IoGetDeviceObjectPointer`, `IoEnumerateDeviceObjectList`, `kMalloc`) can execute at raised IRQL; and the test loader calls `SpoofAll()` directly without the SEH wrapper. Gate `INST_SPOOF` on `KeGetCurrentIrql() == PASSIVE_LEVEL` and fail the request otherwise; make the watchdog treat a mid-chain fault as a module failure, not success.

---

## Summary table

| ID | Sev | Location | Defect |
| --- | --- | --- | --- |
| G01 | HIGH | nicspoof.cpp:569-577 | First-run GUID write: unvalidated pointer + bare `_disable()`/`_enable()`; fault unwinds past `_enable()` → IF stuck off → silent hang (no dump); mapped case silently corrupts NDIS state. Fix exists in the respoof copy only. |
| G02 | HIGH | diskspoof.cpp:86-99 | `serialLen - 2` underflow as `SIZE_T` → ~4KB overwrite of adjacent kernel pool; SEH swallows the fault after the damage. |
| G03 | HIGH | ioctlhook.h:50-54 (+ diskspoof 427-434, 463-470, 656-666) | `IsPointerInSpan` `p+needed` wraps → user-controlled pass-through pointer fields pass the check → unguarded read at DISPATCH → user-triggerable BSOD. |
| G04 | HIGH | ioctl.cpp:226-242 | Timeout return abandons stack `KEVENT`/`IO_STATUS_BLOCK` tied to the pending IRP → eventual completion writes into recycled stack → deferred corruption. |
| G05 | MED | nicspoof.cpp:582-595 | First-run walk: read-then-validate `ifBlockOffset` deref (S06 pattern) + broken `pLastFilter` guard. |
| G06 | MED | diskspoof.cpp:1053, 1002-1036 | Respoof walks stale `devices[]` against refreshed `diskCount` → OOB walk, garbage device pointers into hook/IOCTL paths (S02). |
| G07 | MED | diskspoof.cpp:88-104; nicspoof.cpp:40-55; cpp.cpp/collector.cpp/spinlock.h/VectorEx.h | Completion-IRQL allocation/free through non-IRQL-aware locks (`garbageLock`, vector locks) inside `diskSerialLock` → DPC-preemption deadlock (C09, now reachable). |
| G08 | MED | diskspoof.cpp:1101, 1105-1106, 1154 | Respoof walks missing `pDevice`/`pDeviceHDD` null guards their twins have → null-field deref BSOD. |
| G09 | MED | nicspoof.cpp:670-671 | `GetDevice("\\Device\\Tcp")` result dereferenced unchecked → NULL-deref BSOD when the device is absent (S07). |
| G10 | MED | diskspoof 1130/1184/1284; nicspoof 634/659/681; ioctl.cpp:140-147 | `IoGetDeviceObjectPointer` over-deref of device objects + leaked file references; cumulative over-release → premature device-object free. |
| G11 | MED | diskspoof.cpp:587-588 | `pSerial[12]` read before its span check. |
| G12 | MED | ioctrlhook.cpp:28-33; nicspoof.cpp:73-90, 182-198 | `SystemBuffer`-first buffer selection wrong for OUT_DIRECT/NEITHER: NIC OID spoof writes the 4-byte input (real MAC passes through); TCP rewrite inert. |
| G13 | MED | volumespoof.cpp:108-111 | Fixed 72-byte GUID write over variable-length `UniqueId`, span checked against capacity, not `UniqueIdLength` (S13 half-fixed). |
| G14 | MED | nicspoof.cpp:268, 335-336 | `MiniportIfBlock` offset unvalidated; deref validates base, not base+offset. |
| G15 | MED | nicspoof.cpp:40-55 | `vMACs` uncapped/unlocked growth from completions (feeds G07). |
| G16 | LOW | nicspoof.cpp:156-159 | NSI deny reads `UserBuffer` (output) as input → ineffective for user callers; small MmIsAddressValid TOCTOU. |
| G17 | LOW | volumespoof.cpp:85-92 | Mount-point entry walk not bounded by completed size. |
| G18 | LOW | diskspoof.cpp:608, 655 | `sizeof(PIDENTIFY_DEVICE_DATA)` pointer-size compare (S04) → ATA identify spoof misses. |
| G19 | LOW | diskspoof.cpp:1134-1140 | Respoof leaks old `serial.spoofed`; unlocked iteration safe only by an unstated cap<reserve invariant. |
| G20 | LOW | nicspoof.cpp:133, 176; diskspoof.cpp:713, 815 | Unmatched-device dispatch returns without completing → hung requests (S05 class). |
| G21 | LOW | MemoryEx.cpp:448-470 | SEH can't catch paging faults at DISPATCH; partial copy not rolled back. The S12 fix itself is correct. |
| G22 | LOW | ioctrlhook.cpp:21-42 | Context leak on never-completed IRPs; double-completion turns freed context into a garbage completion call. |
| G23 | LOW | spoof.cpp:28-39; comms.cpp:1685-1689 | Respoof has no IRQL gate; SEH swallow reports partial failures as success; test loader bypasses the wrapper. |

## What was verified correct (for cross-checking the Sol audit)

- The `ChangeIoc`/`FinishIoc` WDM completion contract: correct in both the forward-down and complete-in-place cases; `Control` bits legal in the driver's own slot; the saved sender registration is re-invoked under its original conditions; pending propagation and return values are the canonical patterns (question 1a-1e).
- `Memory::WriteProtected`'s IF save/restore and fault-path restore ordering (question 5a/5b).
- `IocBufferReady`'s use of `IoStatus.Information` as the completed-bytes contract.
- The 76-byte span in `MountPointsIoc` vs the 72-byte write (with the `guidPtr-2` peek in bounds).
- The `DisableFailurePrediction` dedup (`hookedDrivers[16]`) and the 255-entry `diskHooks` bound; the untracked-device forward through `hookInfo[0].Original` (all entries are `\Driver\Disk` devices, so the shared original is correct).
- The removal of the `RaidUnitRegisterInterfaces` storport call (the region is dead code; only the function remains, uncalled) and of `SendIoctl`'s `ObDereferenceObject`.
- The module gating in `spoof.cpp` is complete; `SPOOF_DISABLE_HOT_PATH_MODULES` has no remaining consumers.
- `random_shuffle_ignore_chars`'s `int sz` makes the negative shuffle-length case a no-op — the underflow damage in G02 comes solely from the `SIZE_T` copy, not the shuffle.
- The deny paths in `DiskControlEx` (IDE/NVMe pass-through) are legal completions with no double-completion risk.

## Limitations

Static review only; no build, load, or test. The WDM stack-slot analysis follows the documented `IoSetCompletionRoutine`/`IoCompleteRequest` contract (completion registered in the next-lower slot; unwind checks the completer's own slot first) — worth re-deriving in the Sol audit since the whole layer's correctness rests on it. The `IOCTL_NSI_GETALLPARAM` method decoding (0x12001B → METHOD_NEITHER) is arithmetic from the constant, but the live nsiproxy/nsi IRP-building path could present the input differently for kernel-originated requests. `MmAllocatePagesForMdl` is documented callable at DISPATCH on Server 2008+, but `MmProtectMdlSystemAddress` was not verified — G07's deadlock mechanism does not depend on either. The reference-accounting claim in G10 depends on whether the file-object open holds a counted device reference; either resolution of that internal question leaves the pattern wrong (spurious deref or double release).

**Bottom line:** G01-G04 must be fixed before this loads on real hardware. G01 is the strongest match for the historical wedge signature (silent hang, no dump) and is a one-line-region fix because the corrected code already exists — in the wrong copy of the walk.
