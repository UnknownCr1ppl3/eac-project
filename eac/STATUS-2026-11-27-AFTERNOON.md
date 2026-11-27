# STATUS - Nov 27 afternoon (spoofer rewrite, pre-audit-load)

## TIMER verdict (user asked "can we fix it?")
NO - architecturally impossible on Intel:
- CPUID VM-exits UNCONDITIONALLY in VMX non-root (SDM 25.1.2) - no control
  bit exists to disable it
- VMAware 2.8.1 TIMER: reference = 8xLFENCE + 2 cross-core counter reads
  (~250 cycles); CPUID sample = ~1700 (includes the mandatory exit);
  ratio ~7 vs threshold 2.75. Bare metal ratio ~1.2.
- Even an empty-handler exit costs 700+ cycles -> ratio >= 3.8. Every
  Intel VT-x hypervisor fails TIMER; it's VMAware's designed-in floor.
- VERDICT STAYS "Running on bare metal" (45 < 150). EAC's probes are
  RDTSC-pair based -> covered by the live TSC concealment. Accepted.

## BIOS answer (user asked)
NOTHING. TPM off = BitLocker lockout risk (C: is 100% TPM-protected
XTS-AES; would demand the 48-digit recovery key). tpmhide already denies
EAC's queries per-caller (verified 16:45 + VMAware TPM passes).

## HWID SPOOFER REWRITE (the main work this session)

### Shared IRP layer (ioctrlhook.cpp/.h) - REWRITTEN
- ChangeIoc: saves OldControl; maps MdlAddress into request.Buffer when
  SystemBuffer is null (DIRECT/NEITHER rewrites now legal at completion);
  Control = all three SL_INVOKE bits (spoof must apply to error/cancel
  too, not just success)
- FinishIoc: the correct WDM completion epilogue - IoMarkIrpPending on
  PendingReturned; OldRoutine runs under ITS original Control conditions;
  its return status honored (was: blanket STATUS_SUCCESS = IRP ownership
  corruption class)
- IocBufferReady: NT_SUCCESS + IoStatus.Information >= minimum (capacity
  is not a completion contract - audit S04)
- IsPointerInSpan: derived pointers must land inside the mapped buffer

### disks (S01-S05 fixes) - RE-ENABLED
- All 10+ completion bodies: IocBufferReady + span guards + FinishIoc
- DIRECT passthrough buffers (user VAs): only rewritten when they land
  inside our MDL mapping (S04 crash class eliminated)
- FindFakeDiskSerial: KSPIN_LOCK + strnlen bound + 64-entry cap
- DisableFailurePrediction: hooks DEDUPED per driver object (was: N
  duplicate hooks of the same \Driver\Disk dispatch = EPT chain
  corruption, audit E06) + 255 bound
- DiskControl: untracked devices forward to the shared original (was:
  STATUS_NOT_SUPPORTED drop = broken IRPs for new devices, S05)
- SendIoctl: 30s bounded wait (was: infinite = the hard-hang signature)
  + removed the ObDereferenceObject over-release (S02 UAF)

### nics (S06/S07 fixes) - RE-ENABLED
- NsiControl: NSI IP-net-table denied at DISPATCH by completing the IRP
  ourselves (was: read+memset irp->UserBuffer AFTER the original
  completed it = IRP-after-completion UAF)
- TcpControl: rewritten via ChangeIoc + TcpQueryIoc completion (was:
  same post-original UAF)
- NICIoc: MDL-mapped rewrite + FinishIoc (was: raw
  MmGetSystemAddressForMdl NULL into the spoofer)
- NICControl: SystemBuffer deref guarded
- NDIS filter walks: pChainStart cycle guard (pLastFilter bug made the
  walk process ONE entry), MmIsAddressValid BEFORE every offset deref
- GUID writes: generate-into-local + WriteProtected (was: bare CLI/STI
  + unguarded rnd.bytes into a drifted pointer = bugcheck class)

### volumes (S13 fixes) - RE-ENABLED
- MountPointsIoc: completed-size bound + 64-entry cap + 76-byte span on
  the GUID rewrite
- MountUniqueIoc: span-check on the variable-length UniqueId

### Memory::WriteProtected (S12 fix)
- IF flag saved via __readeflags() and restored (was: unconditional
  _enable() - broke guarded-region callers)

### Still gated off (SPOOF_ENABLE_*=0)
- wmi (S13: unbounded WNODE), usb (S13: descriptor writes), efi (S14:
  persistent NVRAM writes), gpu (S11: pattern-derived NVIDIA call)

## IN FLIGHT
- Sol audit running on the rewrite (audit-sol-spoofer-rewrite.md)
- After audit findings fixed: reboot -> auto-verify2 (load + serial
  probes + VMAware + soak). Real values for comparison:
  - disk: 0026_B768_52E9_0B75. / KINGSTON SKC2500M81000G / S7780101
  - NIC: B0-25-AA-48-A7-38, 94-E2-3C-C2-18-B6
  - volume C: 4c415e7c-d91c-4da5-85e8-f734389d96a3
  - SYSTEM: 06b9e0a0-0569-4c57-9c7e-d35af910394d
- Tools: disk-serial-probe.exe (EAC-style direct IOCTL),
  stats-probe.exe, cpuid-latency-probe.exe

## NOTES
- ATA passthrough IDENTIFY on this NVMe drive natively fails 0x5 (the
  stack rejects ATA on NVMe) - that's bare-metal behavior, not spoofing
- EAC's NVMe dual-source = descriptor vs STORAGE_QUERY protocol-specific
  (covered by StorageQueryNamespaceIoc)
