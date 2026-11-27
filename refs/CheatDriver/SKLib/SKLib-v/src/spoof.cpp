#include "spoof.h"

// STABILITY BUILD (27 Nov 2026): hot-path modules gated OFF and the gate
// actually consulted now. Audit (eac/audit-sol-code-review.md) findings
// S01-S08, S11, S13-S14: the disk/volume/NIC/NSI/USB/WMI modules interpose
// on live IRP dispatch with unchecked lifetimes, and GPU calls a
// pattern-derived private nvlddmkm routine. The crash history matches:
// the 16:45 load ran ONLY smbios+tpm (+ registry identity) and survived
// hours; the 18:56 build re-enabled these modules and the machine was
// dead by 20:53. Re-enable one module at a time after its audit findings
// are fixed, with the user awake and crash dumps on.
//
// 27 Nov ~19:30 (operator decision): identity this session comes from the
// friend's spoofer (SMBIOS raw table patched, MachineGuid set, EDID done).
// The HV loads with pure stealth only - layering our smbios EPT shadow or
// TPM deny on top would rewrite identity values mid-session and create
// raw-table/registry/mssmbios cross-path inconsistencies. The one-time
// registry identity is skipped by the loader (identity-applied.flag).
#define SPOOF_ENABLE_DISKS 0
#define SPOOF_ENABLE_NICS 0
// 27 Nov 12:00 boot-loop post-mortem: the first-run disk walk wrote the
// fake serial through the GUESSED HDD_EXTENSION layout (pHDDSerial at a
// hardcoded offset) into live storport/stornvme extensions - the layout
// drifted, the corrupted extension killed the storage stack (bugchecks
// fired but no dump could be written because the dump path itself was
// dead). Both audits said exactly this (Sol D03/D04, N03: remove
// private-structure writes). Disk serials / NIC MACs need a correct
// per-build offset source (PDB-derived storport symbols), the documented
// registry NetworkAddress path for MACs, or a proper filter - NOT guessed
// layouts. Until then the identity set is the 16:45-proven one:
// SMBIOS shadow + TPM deny + one-time registry identity.
#define SPOOF_ENABLE_VOLUMES 0
#define SPOOF_ENABLE_WMI 0
#define SPOOF_ENABLE_USB 0
#define SPOOF_ENABLE_EFI 0
#define SPOOF_ENABLE_GPU 0
#define SPOOF_ENABLE_SMBIOS 0
#define SPOOF_ENABLE_TPM 0

DWORD64 spoofer::seed = 0;

// standalone no-object function: MSVC forbids __try where C++ unwinding
// is required, and SpoofAll itself uses vectors
NTSTATUS spoofer::SafeSpoofAll(DWORD64 _seed) {
	NTSTATUS ntStatus = STATUS_SUCCESS;
	__try {
		ntStatus = spoofer::SpoofAll(_seed);
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		DbgMsg("[SPOOFER] faulted mid-chain (code 0x%x) - continuing with partial spoof",
			GetExceptionCode());
		ntStatus = STATUS_SUCCESS;
	}
	return ntStatus;
}

NTSTATUS spoofer::SpoofAll(DWORD64 _seed)
{
	bool bSuccessful = true;
	spoofer::seed = _seed;
	// stage markers: 1=volumes 2=disks 3=nics 4=wmi 5=usb 6=smbios 7=efi
	// 8=gpu 9=tpm 10=done - read by the loader's watchdog thread
	SKLib::pUserInfo->spoofStage = 1;
#if SPOOF_ENABLE_VOLUMES
	if (!volumes::Spoof(_seed))
		DbgMsg("[SPOOFER] volumes module failed - continuing");
#endif
	SKLib::pUserInfo->spoofStage = 2;
#if SPOOF_ENABLE_DISKS
	if (!disks::Spoof(_seed))
		DbgMsg("[SPOOFER] disks module failed - continuing");
#endif
	SKLib::pUserInfo->spoofStage = 3;
#if SPOOF_ENABLE_NICS
	if (!nics::Spoof(_seed))
		DbgMsg("[SPOOFER] nics module failed - continuing");
#endif
	SKLib::pUserInfo->spoofStage = 4;
#if SPOOF_ENABLE_WMI
	if (!wmi::SpoofMonitor(_seed))
		DbgMsg("[SPOOFER] monitors module failed - continuing");
#endif
#if SPOOF_ENABLE_USB
	SKLib::pUserInfo->spoofStage = 5;
	if (!usb::Spoof(_seed))
		DbgMsg("[SPOOFER] usb module failed - continuing");
#endif
	SKLib::pUserInfo->spoofStage = 6;
#if SPOOF_ENABLE_SMBIOS
	if (!smbios::Spoof(_seed))
		DbgMsg("[SPOOFER] smbios module failed - continuing");
#endif
#if SPOOF_ENABLE_EFI
	SKLib::pUserInfo->spoofStage = 7;
	if (!efi::Spoof(_seed))
		DbgMsg("[SPOOFER] efi module failed - continuing");
#endif
#if SPOOF_ENABLE_GPU
	SKLib::pUserInfo->spoofStage = 8;
	if (!gpu::Spoof(_seed))
		DbgMsg("[SPOOFER] gpu module failed - continuing (pattern drift on "
			"the current nvlddmkm build is expected - GPU UUID stays real)");
#endif
	SKLib::pUserInfo->spoofStage = 9;
#if SPOOF_ENABLE_TPM
	// TPM hide is best-effort: machines/drivers without the TPM driver
	// objects must not fail the whole spoofer over it
	tpm::Spoof();
#endif
	SKLib::pUserInfo->spoofStage = 10;
	return STATUS_SUCCESS;
}
