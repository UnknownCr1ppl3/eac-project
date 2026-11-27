#include "tpmhide.h"

// EAC's TPM attestation runs in its service process (EasyAntiCheat_EOS.exe,
// EPROCESS ImageFileName truncated to 15 chars: "EasyAntiCheat_EO").
// PsGetProcessImageFileName returns the 15-byte EPROCESS name; a prefix
// match catches both the EOS and legacy service variants.
static bool IsAnticheatProcess() {
	PCHAR pName = winternl::GetProcessImageFileName(CurrentProcess());
	if (!pName || !MmIsAddressValid((PVOID)pName))
		return false;
	if (!_strnicmp(pName, "EasyAntiCheat", 13))
		return true;
	return false;
}

static NTSTATUS(__fastcall* TbsCreateOrig)(PDEVICE_OBJECT, PIRP);
static NTSTATUS(__fastcall* TbsIoCtrlOrig)(PDEVICE_OBJECT, PIRP);
static NTSTATUS(__fastcall* TpmCreateOrig)(PDEVICE_OBJECT, PIRP);
static NTSTATUS(__fastcall* TpmIoCtrlOrig)(PDEVICE_OBJECT, PIRP);

// Complete the IRP as a hard failure so the TBS client concludes the
// TPM is not usable (tbs.dll surfaces TBS_E_TPM_NOT_FOUND-style errors
// and EAC's attestation path degrades the same way it does on a
// TPM-less machine - a state EAC must tolerate for Win10 clients).
static NTSTATUS DenyTpmIrp(PIRP pIrp, NTSTATUS ntStatus) {
	pIrp->IoStatus.Information = 0;
	pIrp->IoStatus.Status = ntStatus;
	IofCompleteRequest(pIrp, 0);
	return ntStatus;
}

static NTSTATUS TbsCreateHook(PDEVICE_OBJECT pDeviceObj, PIRP pIrp) {
	if (IsAnticheatProcess())
		return DenyTpmIrp(pIrp, STATUS_DEVICE_NOT_CONNECTED);
	return TbsCreateOrig(pDeviceObj, pIrp);
}

static NTSTATUS TbsIoCtrlHook(PDEVICE_OBJECT pDeviceObj, PIRP pIrp) {
	if (IsAnticheatProcess())
		return DenyTpmIrp(pIrp, STATUS_DEVICE_NOT_CONNECTED);
	return TbsIoCtrlOrig(pDeviceObj, pIrp);
}

static NTSTATUS TpmCreateHook(PDEVICE_OBJECT pDeviceObj, PIRP pIrp) {
	if (IsAnticheatProcess())
		return DenyTpmIrp(pIrp, STATUS_DEVICE_NOT_CONNECTED);
	return TpmCreateOrig(pDeviceObj, pIrp);
}

static NTSTATUS TpmIoCtrlHook(PDEVICE_OBJECT pDeviceObj, PIRP pIrp) {
	if (IsAnticheatProcess())
		return DenyTpmIrp(pIrp, STATUS_DEVICE_NOT_CONNECTED);
	return TpmIoCtrlOrig(pDeviceObj, pIrp);
}

static bool HookTpmDriver(const char* pDriverObjName,
	NTSTATUS(__fastcall** ppCreateOrig)(PDEVICE_OBJECT, PIRP),
	NTSTATUS(__fastcall* pCreateHook)(PDEVICE_OBJECT, PIRP),
	NTSTATUS(__fastcall** ppIoCtrlOrig)(PDEVICE_OBJECT, PIRP),
	NTSTATUS(__fastcall* pIoCtrlHook)(PDEVICE_OBJECT, PIRP)) {
	PDRIVER_OBJECT pDrivObj = IOCTL::GetDriverObj((char*)pDriverObjName);
	if (!pDrivObj || !MmIsAddressValid(pDrivObj)) {
		DbgMsg("[TPM] driver object not found: %s", pDriverObjName);
		return false;
	}

	// the dispatch table is shared by all devices of the driver; a hook
	// installed twice on the same slot would recurse through the
	// trampoline - skip slots that already point at our hooks
	if (pDrivObj->MajorFunction[IRP_MJ_CREATE] == (PDRIVER_DISPATCH)pCreateHook
		|| pDrivObj->MajorFunction[IRP_MJ_DEVICE_CONTROL] == (PDRIVER_DISPATCH)pIoCtrlHook) {
		DbgMsg("[TPM] %s already hooked", pDriverObjName);
		return true;
	}

	HOOK_SECONDARY_INFO hkCreate = { 0 };
	hkCreate.pOrigFn = (PVOID*)ppCreateOrig;
	if (!EPT::HookExec(pDrivObj->MajorFunction[IRP_MJ_CREATE], pCreateHook, hkCreate)) {
		DbgMsg("[TPM] failed hooking %s IRP_MJ_CREATE", pDriverObjName);
		return false;
	}

	HOOK_SECONDARY_INFO hkIoCtrl = { 0 };
	hkIoCtrl.pOrigFn = (PVOID*)ppIoCtrlOrig;
	if (!EPT::HookExec(pDrivObj->MajorFunction[IRP_MJ_DEVICE_CONTROL], pIoCtrlHook, hkIoCtrl)) {
		DbgMsg("[TPM] failed hooking %s IRP_MJ_DEVICE_CONTROL", pDriverObjName);
		return false;
	}

	DbgMsg("[TPM] hooked %s CREATE + DEVICE_CONTROL", pDriverObjName);
	return true;
}

bool tpm::Spoof() {
	// tbs.sys: kernel TPM broker serving tbs.dll (Tbsi_* usermode API)
	HookTpmDriver("\\Driver\\tbs",
		&TbsCreateOrig, TbsCreateHook,
		&TbsIoCtrlOrig, TbsIoCtrlHook);

	// tpm.sys: TPM class driver - second path in case a client bypasses
	// TBS and talks to the TPM device directly
	HookTpmDriver("\\Driver\\TPM",
		&TpmCreateOrig, TpmCreateHook,
		&TpmIoCtrlOrig, TpmIoCtrlHook);

	return true;
}
