#include "main.h"
#include "spoof.h"
#include "comms.h"
#include "iommu.h"

#pragma warning (disable:4302)
#pragma warning (disable:4311)

	// remove the now-duplicated local wrapper from main.cpp (kept the
	// SEH armor only in spoofer::SafeSpoofAll)

NTSTATUS DriverEntry(PDRIVER_OBJECT pDriverObj, PUNICODE_STRING pRegistryPath) {
    SKLib::Init();
    DbgMsg("[ENTRY] Current driver name: %ls", SKLib::CurrentDriverName);

    if (!MmIsAddressValid(SKLib::pUserInfo)
        //|| !MmIsAddressValid(SKLib::pUserInfo->cleanupData.pPreHv)
        ) {
        DbgMsg("[ENTRY] User info is invalid: %p", SKLib::pUserInfo);
        return SKLIB_USER_INFO_INVALID;
    }
    *SKLib::pUserInfo = *(USERMODE_INFO*)pRegistryPath;

    offsets = SKLib::pUserInfo->offsets;

    winternl::InitImageInfo(pDriverObj);

    identity::Init();

    if (SKLib::pUserInfo->pIdtCopy) {
        KeSetSystemAffinityThread(1ull << SKLib::pUserInfo->cpuIdx);
        IDTGateDescriptor64* pOrigIDT = (IDTGateDescriptor64*)CPU::GetIdtBase();
        Memory::WriteProtected(pOrigIDT, SKLib::pUserInfo->pIdtCopy, 20 * sizeof(IDTGateDescriptor64));
        DbgMsg("[POST-HV] Restored modified IDT for core: 0x%llx", SKLib::pUserInfo->cpuIdx);
        KeRevertToUserAffinityThread();

        KAFFINITY affinity = { 0 };
        affinity = (1ULL << CPU::GetCPUCount()) - 1;
        ULONG ulLen = 0;
        winternl::ZwSetInformationProcess(NtCurrentProcess(), PROCESSINFOCLASS::ProcessAffinityMask, &affinity, sizeof(affinity));
    }

    if (SKLib::pUserInfo->cleanupData.pDriverName[0]) {
        if (SKLib::pUserInfo->cleanupData.hDevice) {
            if (!winternl::ClearMmUnloadedDrivers(SKLib::pUserInfo->cleanupData.hDevice)) {
                DbgMsg("[CLEANUP] MmUnloadedDrivers could not be cleared!");
            }
        }
        if (SKLib::pUserInfo->cleanupData.dwTimestamp) {
            //On windows 11 this causes a kernel security bugcheck, do this cleanup inside the loader!
            if (!winternl::ClearPIDDBCacheTable(SKLib::pUserInfo->cleanupData.pDriverName, SKLib::pUserInfo->cleanupData.dwTimestamp)) {
                DbgMsg("[CLEANUP] PIDDBCacheTable could not be cleared!");
            }
        }
        if (!winternl::ClearKernelHashBucketList(SKLib::pUserInfo->cleanupData.pDriverName)) {
            DbgMsg("[CLEANUP] KernelHashBucketList could not be cleared!");
        }
    }

    vmm::Init();

    if (!iommu::Init()) {
        DbgMsg("[DMA] Failed initializing DMA protection!");
        return SKLIB_IOMMU_NOT_PRESENT;
    }

    if (!EPT::HideDriver()) {
        DbgMsg("[EPT] Could not hide driver!");
        return SKLIB_EPT_FAILED;
    }
    else {
        DbgMsg("[EPT] Driver hidden!");
    }

    if (comms::Init()) {
        SKLib::pUserInfo->callbackAddress = (ULONG64)comms::Entry;
    }
    else {
        DbgMsg("[COMMS] Failed initialising!");
        return SKLIB_SETUP_FAILED;
    }

    if (SKLib::pUserInfo->spooferSeed) {
        // soft: SpoofAll logs per-module failures and always succeeds so a
        // pattern-drifted module can never abort the HV load
        spoofer::SafeSpoofAll(SKLib::pUserInfo->spooferSeed);
    }

    vmm::Virtualise();

    if (!CPU::IsHypervOn(vmcall::GetCommunicationKey())) {
        DbgMsg("[VIRTUALIZATION] Failed virtualizing!");
        return SKLIB_VIRTUALIZATION_FAILED;
    }

    paging::RestoreMapPage();

    winternl::FixSectionPermissions();

    if (MmIsAddressValid(SKLib::pUserInfo->cleanupData.pPreHv)) {
        threading::Sleep(1000);
        // the pre-hv image is NOT zeroed/freed anymore: its comms thread
        // only stops via the DB_STOP int3 handshake, and if that handshake
        // is ever missed the thread would execute freed/reused pool - the
        // 0x101 crash class. The image is unmapped from module lists and
        // hidden; leaking 26KB is the safe trade. (The comms thread itself
        // is harmless: 1ms-delay loop that no longer touches dead frames.)
        DbgMsg("[CLEANUP] Pre-hv driver left mapped (stability fix)");
        PE pe(SKLib::pUserInfo->cleanupData.pPreHv);
        (void)pe;
    }

    return STATUS_SUCCESS;
}