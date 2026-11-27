#include "nicspoof.h"

#define MAC_MAX_LENGTH 6
typedef struct _NETADDR_STANDARD {
	char raw[MAC_MAX_LENGTH];
} NETADDR_STANDARD, * PNETADDR_STANDARD;

typedef struct _MAC_MODIFICATION_DATA {
	NETADDR_STANDARD spoofed;
	NETADDR_STANDARD orig;

	__forceinline bool operator==(_MAC_MODIFICATION_DATA& rhs) {
		return memcmp(this, &rhs, sizeof(*this)) == 0;
	}
	__forceinline bool operator!=(_MAC_MODIFICATION_DATA& rhs) {
		return !(*this == rhs);
	}
} MAC_MODIFICATION_DATA, * PMAC_MODIFICATION_DATA;

vector<PMAC_MODIFICATION_DATA>* vMACs = nullptr;

typedef NTSTATUS(*fnNicCtrl)(PDEVICE_OBJECT device, PIRP irp);
fnNicCtrl pTcpCtrlOrig = nullptr;
NICS NICs = { 0 };
NICS NSIs = { 0 };

bool FindFakeNicMac(char* pOriginal, bool bAddIfNotFound = true) {
#ifdef DUMMY_SERIAL
	bool bFound = true;
	RtlCopyMemory(pOriginal, DUMMY_SERIAL, MAC_MAX_LENGTH);
#else
	bool bFound = false;
	for (auto& MAC : *vMACs) {
		if (!memcmp(MAC->orig.raw, pOriginal, sizeof(MAC->orig))) {
			Memory::WriteProtected(pOriginal, MAC->spoofed.raw, sizeof(MAC->orig));
			bFound = true;
			break;
		}
	}
	if (!bFound && bAddIfNotFound) {
		PMAC_MODIFICATION_DATA pBuf = (PMAC_MODIFICATION_DATA)cpp::kMallocZero(sizeof(*pBuf), PAGE_READWRITE);
		RtlCopyMemory(pBuf->orig.raw, pOriginal, sizeof(pBuf->orig));
		RtlCopyMemory(pBuf->spoofed.raw, pOriginal, sizeof(pBuf->spoofed));
		rnd.bytes(pBuf->spoofed.raw + 3, sizeof(pBuf->spoofed) - 3);

		DbgMsg("[NIC] Changed MAC from %1x-%1x-%1x-%1x-%1x-%1x to %1x-%1x-%1x-%1x-%1x-%1x",
			(unsigned char)pBuf->orig.raw[0], (unsigned char)pBuf->orig.raw[1], (unsigned char)pBuf->orig.raw[2], (unsigned char)pBuf->orig.raw[3], (unsigned char)pBuf->orig.raw[4], (unsigned char)pBuf->orig.raw[5],
			(unsigned char)pBuf->spoofed.raw[0], (unsigned char)pBuf->spoofed.raw[1], (unsigned char)pBuf->spoofed.raw[2], (unsigned char)pBuf->spoofed.raw[3], (unsigned char)pBuf->spoofed.raw[4], (unsigned char)pBuf->spoofed.raw[5]
		);

		Memory::WriteProtected(pOriginal, pBuf->spoofed.raw, sizeof(pBuf->spoofed));
		vMACs->Append(pBuf);

		bFound = true;
	}
#endif

	return bFound;
}

bool FindFakeNicMacReset(char* pSpoofed) {
	for (auto& MAC : *vMACs) {
		if (!memcmp(MAC->spoofed.raw, pSpoofed, sizeof(MAC->orig))) {
			Memory::WriteProtected(pSpoofed, MAC->orig.raw, sizeof(MAC->orig));
			break;
		}
	}

	return true;
}

#pragma warning (disable: 4995)
NTSTATUS NICIoc(PDEVICE_OBJECT device, PIRP irp, PVOID context) {
	if (MmIsAddressValid(context)) {
		IOC_REQUEST request = *(PIOC_REQUEST)context;
		ExFreePool(context);

		// ChangeIoc already mapped MdlAddress into request.Buffer (an OID
		// MAC query is OUT_DIRECT); rewrite through that system VA - a raw
		// MmGetSystemAddressForMdl here can fail and the old code passed
		// the NULL straight into the MAC spoofer (audit S07)
		if (IocBufferReady(irp, request, 6)) {
			FindFakeNicMac((char*)request.Buffer);
		}

		return FinishIoc(device, irp, request);
	}

	return STATUS_CONTINUE_COMPLETION;
}

NTSTATUS NICControl(PDEVICE_OBJECT device, PIRP irp) {
	for (DWORD i = 0; i < NICs.Length; ++i) {
		PNIC_DRIVER driver = &NICs.Drivers[i];

		if (driver->Original &&
			driver->DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] == device->DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL]) {
			if (cpp::IsKernelAddress(irp)) {
				PIO_STACK_LOCATION ioc = IoGetCurrentIrpStackLocation(irp);
				if (!MmIsAddressValid(ioc))
					return driver->Original(device, irp);

				switch (ioc->Parameters.DeviceIoControl.IoControlCode) {
				case IOCTL_NDIS_QUERY_GLOBAL_STATS: {
					// the OID is the 4-byte input buffer - guard it before
					// the deref (audit S07: unchecked SystemBuffer)
					PDWORD pOid = (PDWORD)irp->AssociatedIrp.SystemBuffer;
					if (pOid
						&& ioc->Parameters.DeviceIoControl.InputBufferLength >= sizeof(DWORD)) {
						switch (*pOid) {
						case OID_802_3_PERMANENT_ADDRESS:
						case OID_802_3_CURRENT_ADDRESS:
						case OID_802_5_PERMANENT_ADDRESS:
						case OID_802_5_CURRENT_ADDRESS:
						case OID_WAN_PERMANENT_ADDRESS:
						case OID_WAN_CURRENT_ADDRESS:
						case OID_ARCNET_PERMANENT_ADDRESS:
						case OID_ARCNET_CURRENT_ADDRESS:
							ChangeIoc(ioc, irp, NICIoc);
							break;
						}
					}

					break;
				}
				}
			}

			return driver->Original(device, irp);
		}
	}

	return STATUS_SUCCESS;
}

NTSTATUS NsiControl(PDEVICE_OBJECT device, PIRP irp) {
	for (DWORD i = 0; i < NSIs.Length; ++i) {
		PNIC_DRIVER driver = &NSIs.Drivers[i];

		if (driver->Original &&
			driver->DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] == device->DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL]) {
			if (cpp::IsKernelAddress(irp)) {
				PIO_STACK_LOCATION ioc = IoGetCurrentIrpStackLocation(irp);
				if (!MmIsAddressValid(ioc))
					return driver->Original(device, irp);

				switch (ioc->Parameters.DeviceIoControl.IoControlCode) {
				case IOCTL_NSI_GETALLPARAM: {
					// Read the NSI type at DISPATCH time (caller context,
					// UserBuffer valid) and deny the IP-net-table query by
					// completing the IRP ourselves. NEVER touch the IRP
					// after calling the original: a synchronous completion
					// frees an I/O-manager-built IRP and the old code read
					// and memset'd irp->UserBuffer after exactly that
					// (audit S07: IRP-after-completion UAF).
					PNSI_PARAMS params = (PNSI_PARAMS)irp->UserBuffer;
					if (MmIsAddressValid(params)
						&& cpp::IsKernelAddress((PVOID)params)
						&& (NSI_GET_IP_NET_TABLE == params->Type)
						) {
						irp->IoStatus.Information = 0;
						irp->IoStatus.Status = STATUS_ACCESS_DENIED;
						IofCompleteRequest(irp, IO_NO_INCREMENT);
						return STATUS_ACCESS_DENIED;
					}

					return driver->Original(device, irp);
				}
				}
			}

			return driver->Original(device, irp);
		}
	}

	return STATUS_SUCCESS;
}

// completion for IOCTL_TCP_QUERY_INFORMATION_EX: the IFEntry lands in the
// request's MDL-mapped output (ChangeIoc maps it) - rewrite if_physaddr
// there instead of after the original completes the IRP
NTSTATUS TcpQueryIoc(PDEVICE_OBJECT device, PIRP irp, PVOID context) {
	if (MmIsAddressValid(context)) {
		IOC_REQUEST request = *(PIOC_REQUEST)context;
		ExFreePool(context);

		if (IocBufferReady(irp, request, sizeof(IFEntry))) {
			IFEntry* IfEntry = (IFEntry*)request.Buffer;
			if (IsPointerInSpan(IfEntry->if_physaddr, request.Buffer, request.BufferLength, 6)) {
				FindFakeNicMac((char*)IfEntry->if_physaddr);
			}
		}

		return FinishIoc(device, irp, request);
	}

	return STATUS_CONTINUE_COMPLETION;
}

NTSTATUS TcpControl(PDEVICE_OBJECT device, PIRP irp) {
	if (cpp::IsKernelAddress(irp)) {
		PIO_STACK_LOCATION ioc = IoGetCurrentIrpStackLocation(irp);
		if (!MmIsAddressValid(ioc))
			return pTcpCtrlOrig(device, irp);

		switch (ioc->Parameters.DeviceIoControl.IoControlCode) {
		case IOCTL_TCP_QUERY_INFORMATION_EX:
			// rewrite via completion: the old code read irp->UserBuffer
			// AFTER pTcpCtrlOrig returned - if the IRP completed
			// synchronously it was already freed (UAF, audit S07)
			ChangeIoc(ioc, irp, TcpQueryIoc);
			break;
		}
	}

	return pTcpCtrlOrig(device, irp);
}

bool nics::Spoof(DWORD64 seed)
{
	bool bRes = false;
	vector<PVOID> filterList;
	filterList.reserve(64);

	auto pDeviceObj = IOCTL::GetDevice("\\Device\\ndis");
	if (!pDeviceObj) {
		DbgMsg("[IOCTL] Could not find ndis driver object!");
		return false;
	}

	PVOID pNdisBase = pDeviceObj->DriverObject->DriverStart;
	if (!pNdisBase) {
		DbgMsg("[MEMORY] Failed getting ndis.sys base");
		return false;
	}

	DWORD64 ndisFilterBlockOffset = offsets.NdisGlobalFilterList;
	if (!VALID_OFFSET(ndisFilterBlockOffset)) {
		DbgMsg("[REGISTRY] Failed getting ndisGlobalFilterList offset");
		return false;
	}
	PVOID ndisGlobalFilterList = *(PVOID*)((DWORD64)pNdisBase + ndisFilterBlockOffset);

	DWORD64 nextFilterOffset = offsets.FilterBlockNextFilter;
	if (!VALID_OFFSET(nextFilterOffset)) {
		DbgMsg("[REGISTRY] Failed getting _NDIS_FILTER_BLOCK!NextFilter offset");
		return false;
	}

	DWORD64 miniportOffset = offsets.FilterBlockMiniport;
	if (!VALID_OFFSET(miniportOffset)) {
		DbgMsg("[REGISTRY] Failed getting _NDIS_FILTER_BLOCK!Miniport offset");
		return false;
	}

	DWORD64 filterInstanceNameOffset = offsets.FilterBlockInstanceName;
	if (!VALID_OFFSET(filterInstanceNameOffset)) {
		DbgMsg("[REGISTRY] Failed getting _NDIS_FILTER_BLOCK!FilterInstanceName offset");
		return false;
	}

	DWORD64 ifBlockOffset = offsets.FilterBlockIfBlock;
	if (!VALID_OFFSET(ifBlockOffset)) {
		DbgMsg("[REGISTRY] Failed getting _NDIS_FILTER_BLOCK!IfBlock offset");
		return false;
	}

	DWORD64 ifBlockMiniportOffset = offsets.MiniportIfBlock;

	DWORD64 ifInterfaceGuid = offsets.MiniportBlockInterfaceGuid;
	if (!VALID_OFFSET(ifInterfaceGuid)) {
		DbgMsg("[REGISTRY] Failed getting _NDIS_MINIPORT_BLOCK!InterfaceGuid offset");
		return false;
	}

	DWORD64 miniportLowestFilterOffset = offsets.MiniportBlockLowestFilter;
	if (!VALID_OFFSET(miniportLowestFilterOffset)) {
		DbgMsg("[REGISTRY] Failed getting _NDIS_MINIPORT_BLOCK!LowestFilter offset");
		return false;
	}

	DWORD64 miniportHighestFilterOffset = offsets.MiniportBlockHighestFilter;
	if (!VALID_OFFSET(miniportHighestFilterOffset)) {
		DbgMsg("[REGISTRY] Failed getting _NDIS_MINIPORT_BLOCK!HighestFilter offset");
		return false;
	}

	DWORD64 ifPhyAddressOffset = offsets.IfBlockPhy;
	if (!VALID_OFFSET(ifPhyAddressOffset)) {
		DbgMsg("[REGISTRY] Failed getting _NDIS_IF_BLOCK!ifPhysAddress offset");
		return false;
	}

	DWORD64 PermanentPhysAddressOffset = offsets.IfBlockPermanentPhy;
	if (!VALID_OFFSET(PermanentPhysAddressOffset)) {
		DbgMsg("[REGISTRY] Failed getting _NDIS_IF_BLOCK!PermanentPhysAddress offset");
		return false;
	}

	DWORD64 PendingMacAddressOffset = offsets.MiniportPendingMacAddress;
	if (!VALID_OFFSET(PendingMacAddressOffset)) {
		DbgMsg("[REGISTRY] Failed getting _NDIS_MINIPORT_BLOCK!PendingMacAddress offset");
		return false;
	}

	rnd.setSeed(seed);
	rnd.setSecLevel(random::SecurityLevel::PREDICTABLE);

	if (!vMACs) {
		vMACs = (vector<PMAC_MODIFICATION_DATA>*)cpp::kMalloc(sizeof(*vMACs), PAGE_READWRITE);
		RtlZeroMemory(vMACs, sizeof(*vMACs));
		vMACs->Init();
		vMACs->reserve(64);
	}
	else {
		for (int walkIter = 0; MmIsAddressValid((PVOID)ndisGlobalFilterList) && walkIter < 64; walkIter++) { // bounded: drifted offsets can form cycles - never hang the loader
			PCHAR pCurrentFilter = (PCHAR)ndisGlobalFilterList;
			if (!MmIsAddressValid((PVOID)((DWORD64)pCurrentFilter + nextFilterOffset))) {
				DbgMsg("[NIC] filter link unreadable: %p", pCurrentFilter);
				break;
			}
			ndisGlobalFilterList = *(PVOID*)((DWORD64)pCurrentFilter + nextFilterOffset);

			// guard every offset read BEFORE the deref (audit S06)
			PVOID pLowestMiniportFilter = MmIsAddressValid((PVOID)(pCurrentFilter + miniportLowestFilterOffset)) ? *(PVOID*)(pCurrentFilter + miniportLowestFilterOffset) : nullptr;
			PVOID pHighestMiniportFilter = MmIsAddressValid((PVOID)(pCurrentFilter + miniportHighestFilterOffset)) ? *(PVOID*)(pCurrentFilter + miniportHighestFilterOffset) : nullptr;

			filterList.emplace_back(pCurrentFilter);
			filterList.emplace_back(pLowestMiniportFilter);
			filterList.emplace_back(pHighestMiniportFilter);

			if (!MmIsAddressValid((PVOID)(pCurrentFilter + miniportOffset))) continue;
			if (!MmIsAddressValid((PVOID)(pCurrentFilter + miniportOffset))) continue;
		DWORD64 pMiniportBlock = *(DWORD64*)(pCurrentFilter + miniportOffset);
			if (MmIsAddressValid((PVOID)pMiniportBlock)) {
				auto pNdisIfBlock = *(PNDIS_IF_BLOCK*)(pMiniportBlock + ifBlockMiniportOffset);
				if (MmIsAddressValid(pNdisIfBlock)) {
					auto pIfPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->ifPhysAddress);
					auto pPermanentPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->PermanentPhysAddress);

					if (MmIsAddressValid(pIfPhysAddress)) {
						FindFakeNicMacReset((char*)pIfPhysAddress->Address);
					}
					if (MmIsAddressValid(pPermanentPhysAddress)) {
						FindFakeNicMacReset((char*)pPermanentPhysAddress->Address);
					}
				}

				GUID* pGuid = (PGUID)(pMiniportBlock + ifInterfaceGuid);
				// generate the new halves into a local, then a guarded write:
				// the old code wrote a drifted pointer under bare CLI/STI with
				// no fault handling (audit S06 - a bad pGuid = bugcheck, and
				// _enable() fired even if we arrived with IF clear)
				if (pGuid && MmIsAddressValid(pGuid)) {
					rnd.setSeed(spoofer::seed);
					GUID newGuid = *pGuid;
					rnd.bytes((char*)&newGuid.Data2, sizeof(newGuid.Data2));
					rnd.bytes((char*)&newGuid.Data3, sizeof(newGuid.Data3));
					Memory::WriteProtected(&pGuid->Data2, &newGuid.Data2, sizeof(newGuid.Data2) + sizeof(newGuid.Data3) + sizeof(newGuid.Data4));
				}
			}
		}

		for (auto pFilter : filterList) {
			// cycle guard: remember where this chain started (the old
			// pLastFilter was updated to the NEXT pointer every iteration,
			// failing the loop condition immediately - the walk processed
			// exactly ONE filter block per list entry; audit S06)
			PVOID pChainStart = pFilter;
			for (int walkIter = 0; MmIsAddressValid(pFilter) && (pFilter != pChainStart || walkIter == 0) && pFilter != nullptr && walkIter < 64; walkIter++) {
				PCHAR pCurrentFilter = (PCHAR)pFilter;
				if (MmIsAddressValid((PVOID)((DWORD64)pFilter + nextFilterOffset))) {
					pFilter = *(PVOID*)((DWORD64)pFilter + nextFilterOffset);
				}
				else {
					DbgMsg("[NIC] pFilter not valid: %p", pFilter);
					pFilter = nullptr;
				}

				PNDIS_IF_BLOCK pNdisIfBlock = nullptr;
				// guard the SOURCE before the deref - the old code read the
				// pointer first and validated the RESULT (the read itself
				// faults on a drifted offset; audit S06)
				if (!MmIsAddressValid((PVOID)(pCurrentFilter + ifBlockOffset))) {
					continue;
				}
				pNdisIfBlock = *(PNDIS_IF_BLOCK*)(pCurrentFilter + ifBlockOffset);
				if (!MmIsAddressValid(pNdisIfBlock)) {
					DbgMsg("[NIC] NDIS block not valid: %p", pNdisIfBlock);
					continue;
				}
				PIF_PHYSICAL_ADDRESS_LH pIfPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->ifPhysAddress);
				PIF_PHYSICAL_ADDRESS_LH pPermanentPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->PermanentPhysAddress);

				if (MmIsAddressValid(pIfPhysAddress)) {
					FindFakeNicMacReset((char*)pIfPhysAddress->Address);
				}
				if (MmIsAddressValid(pPermanentPhysAddress)) {
					FindFakeNicMacReset((char*)pPermanentPhysAddress->Address);
				}
			}
		}

		for (auto& mac : *vMACs) {
			memcpy(mac->spoofed.raw, mac->orig.raw, sizeof(mac->spoofed));
		}

		for (int walkIter = 0; MmIsAddressValid((PVOID)ndisGlobalFilterList) && walkIter < 64; walkIter++) { // bounded: drifted offsets can form cycles - never hang the loader
			PCHAR pCurrentFilter = (PCHAR)ndisGlobalFilterList;
			if (!MmIsAddressValid((PVOID)((DWORD64)pCurrentFilter + nextFilterOffset))) {
				DbgMsg("[NIC] filter link unreadable: %p", pCurrentFilter);
				break;
			}
			ndisGlobalFilterList = *(PVOID*)((DWORD64)pCurrentFilter + nextFilterOffset);

			// guard every offset read BEFORE the deref (audit S06)
			PVOID pLowestMiniportFilter = MmIsAddressValid((PVOID)(pCurrentFilter + miniportLowestFilterOffset)) ? *(PVOID*)(pCurrentFilter + miniportLowestFilterOffset) : nullptr;
			PVOID pHighestMiniportFilter = MmIsAddressValid((PVOID)(pCurrentFilter + miniportHighestFilterOffset)) ? *(PVOID*)(pCurrentFilter + miniportHighestFilterOffset) : nullptr;

			if (!MmIsAddressValid((PVOID)(pCurrentFilter + miniportOffset))) continue;
			if (!MmIsAddressValid((PVOID)(pCurrentFilter + miniportOffset))) continue;
		DWORD64 pMiniportBlock = *(DWORD64*)(pCurrentFilter + miniportOffset);
			if (MmIsAddressValid((PVOID)pMiniportBlock)) {
				//auto pNdisIfBlock = *(PNDIS_IF_BLOCK*)(pMiniportBlock + ifBlockMiniportOffset);
				//if (MmIsAddressValid(pNdisIfBlock)) {
				//	auto pIfPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->ifPhysAddress);
				//	auto pPermanentPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->PermanentPhysAddress);
				//
				//	if (MmIsAddressValid(pIfPhysAddress)) {
				//		FindFakeNicMac((char*)pIfPhysAddress->Address);
				//	}
				//	if (MmIsAddressValid(pPermanentPhysAddress)) {
				//		FindFakeNicMac((char*)pPermanentPhysAddress->Address);
				//	}
				//}

				GUID* pGuid = (PGUID)(pMiniportBlock + ifInterfaceGuid);
				// generate the new halves into a local, then a guarded write:
				// the old code wrote a drifted pointer under bare CLI/STI with
				// no fault handling (audit S06 - a bad pGuid = bugcheck, and
				// _enable() fired even if we arrived with IF clear)
				if (pGuid && MmIsAddressValid(pGuid)) {
					rnd.setSeed(spoofer::seed);
					GUID newGuid = *pGuid;
					rnd.bytes((char*)&newGuid.Data2, sizeof(newGuid.Data2));
					rnd.bytes((char*)&newGuid.Data3, sizeof(newGuid.Data3));
					Memory::WriteProtected(&pGuid->Data2, &newGuid.Data2, sizeof(newGuid.Data2) + sizeof(newGuid.Data3) + sizeof(newGuid.Data4));
				}
			}
		}

		for (auto pFilter : filterList) {
			// cycle guard: remember where this chain started (the old
			// pLastFilter was updated to the NEXT pointer every iteration,
			// failing the loop condition immediately - the walk processed
			// exactly ONE filter block per list entry; audit S06)
			PVOID pChainStart = pFilter;
			for (int walkIter = 0; MmIsAddressValid(pFilter) && (pFilter != pChainStart || walkIter == 0) && pFilter != nullptr && walkIter < 64; walkIter++) {
				PCHAR pCurrentFilter = (PCHAR)pFilter;
				if (MmIsAddressValid((PVOID)((DWORD64)pFilter + nextFilterOffset))) {
					pFilter = *(PVOID*)((DWORD64)pFilter + nextFilterOffset);
				}
				else {
					DbgMsg("[NIC] pFilter not valid: %p", pFilter);
					pFilter = nullptr;
				}

				PNDIS_IF_BLOCK pNdisIfBlock = nullptr;
				// guard the SOURCE before the deref - the old code read the
				// pointer first and validated the RESULT (the read itself
				// faults on a drifted offset; audit S06)
				if (!MmIsAddressValid((PVOID)(pCurrentFilter + ifBlockOffset))) {
					continue;
				}
				pNdisIfBlock = *(PNDIS_IF_BLOCK*)(pCurrentFilter + ifBlockOffset);
				if (!MmIsAddressValid(pNdisIfBlock)) {
					DbgMsg("[NIC] NDIS block not valid: %p", pNdisIfBlock);
					continue;
				}
				PIF_PHYSICAL_ADDRESS_LH pIfPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->ifPhysAddress);
				PIF_PHYSICAL_ADDRESS_LH pPermanentPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->PermanentPhysAddress);

				if (MmIsAddressValid(pIfPhysAddress)) {
					FindFakeNicMac((char*)pIfPhysAddress->Address);
				}
				if (MmIsAddressValid(pPermanentPhysAddress)) {
					FindFakeNicMac((char*)pPermanentPhysAddress->Address);
				}
			}
		}
		return true;
	}

	// interposition infrastructure (gated - see spoof.h). The data-level
	// NIC identity work is the NDIS filter-block walk below (MAC writes +
	// interface GUIDs); the dispatch hooks never install with the gate off.
	HOOK_SECONDARY_INFO hkSecondaryInfo = { 0 };
	PDRIVER_OBJECT pDrivObj = nullptr;

#if SPOOF_ENABLE_IRP_INTERCEPTION
	pDrivObj = IOCTL::GetDriverObj("\\Driver\\nsiproxy");
	if (!pDrivObj || !MmIsAddressValid(pDrivObj)) {
		DbgMsg("[NIC] nsiproxy driver object not found - NIC spoofing skipped");
		return false;
	}
	NSIs.Drivers[NSIs.Length].DriverObject = pDrivObj;
	hkSecondaryInfo.pOrigFn = (PVOID*)&NSIs.Drivers[NSIs.Length].Original;

	vmm::vHooks->reserve(20);

	if (!EPT::HookExec(pDrivObj->MajorFunction[IRP_MJ_DEVICE_CONTROL], NsiControl, hkSecondaryInfo)) {
		DbgMsg("[NIC] Failed hooking nsiproxy IoDeviceCtrl");
		bRes = false;
	}
	else {
		DbgMsg("[NIC] Hooked nsiproxy IoDeviceCtrl");
		NSIs.Length++;
		bRes = true;
	}
	ObDereferenceObject(pDrivObj);
	if (!bRes)
		return false;
#endif

#pragma region "registry"

	//vector<string> toDeleteKeys;
	//string rootKey("SYSTEM\\CurrentControlSet\\Control\\Nsi");
	//string subKey;
	//registry::KeyEnumerator keyEnum(rootKey.c_str());
	//while (keyEnum.Next(subKey)) {
	//	toDeleteKeys.Append(rootKey + "\\" + subKey);
	//}
	//
	//for (auto& key : toDeleteKeys) {
	//	registry::Delete(key);
	//}

#pragma endregion

#pragma region "Filters"

	DWORD spoofedNICs = 0;

	for (int walkIter = 0; MmIsAddressValid((PVOID)ndisGlobalFilterList) && walkIter < 64; walkIter++) { // bounded: drifted offsets can form cycles - never hang the loader
		PCHAR pCurrentFilter = (PCHAR)ndisGlobalFilterList;
		if (!MmIsAddressValid((PVOID)((DWORD64)pCurrentFilter + nextFilterOffset))) {
			DbgMsg("[NIC] filter link unreadable: %p", pCurrentFilter);
			break;
		}
		ndisGlobalFilterList = *(PVOID*)((DWORD64)pCurrentFilter + nextFilterOffset);

		PVOID pLowestMiniportFilter = MmIsAddressValid((PVOID)(pCurrentFilter + miniportLowestFilterOffset)) ? *(PVOID*)(pCurrentFilter + miniportLowestFilterOffset) : nullptr;
		PVOID pHighestMiniportFilter = MmIsAddressValid((PVOID)(pCurrentFilter + miniportHighestFilterOffset)) ? *(PVOID*)(pCurrentFilter + miniportHighestFilterOffset) : nullptr;

		filterList.emplace_back(pCurrentFilter);
		filterList.emplace_back(pLowestMiniportFilter);
		filterList.emplace_back(pHighestMiniportFilter);

		if (!MmIsAddressValid((PVOID)(pCurrentFilter + miniportOffset))) continue;
		DWORD64 pMiniportBlock = *(DWORD64*)(pCurrentFilter + miniportOffset);
		if (MmIsAddressValid((PVOID)pMiniportBlock)) {
			//auto pNdisIfBlock = *(PNDIS_IF_BLOCK*)(pMiniportBlock + ifBlockMiniportOffset);
			//if (MmIsAddressValid(pNdisIfBlock)) {
			//	auto pIfPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->ifPhysAddress);
			//	auto pPermanentPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->PermanentPhysAddress);
			//
			//	if (MmIsAddressValid(pIfPhysAddress)) {
			//		FindFakeNicMac((char*)pIfPhysAddress->Address);
			//	}
			//	if (MmIsAddressValid(pPermanentPhysAddress)) {
			//		FindFakeNicMac((char*)pPermanentPhysAddress->Address);
			//	}
			//}

			GUID* pGuid = (PGUID)(pMiniportBlock + ifInterfaceGuid);
			// audit G01: generate into a local then a guarded write - the bare
			// CLI/STI + direct rnd.bytes on a drifted pointer could fault past
			// the _enable() and leave this CPU with interrupts off forever
			if (pGuid && MmIsAddressValid(pGuid)) {
				rnd.setSeed(spoofer::seed);
				GUID newGuid = *pGuid;
				rnd.bytes((char*)&newGuid.Data2, sizeof(newGuid.Data2));
				rnd.bytes((char*)&newGuid.Data3, sizeof(newGuid.Data3));
				Memory::WriteProtected(&pGuid->Data2, &newGuid.Data2, sizeof(newGuid.Data2) + sizeof(newGuid.Data3) + sizeof(newGuid.Data4));
			}
		}
	}

	for (auto pFilter : filterList) {
		// audit G05: cycle guard against the chain start; the old pLastFilter
		// was updated to the NEXT pointer every iteration and failed the loop
		// condition immediately (one entry per list head)
		PVOID pChainStart = pFilter;
		for (int walkIter = 0; MmIsAddressValid(pFilter) && (pFilter != pChainStart || walkIter == 0) && pFilter != nullptr && walkIter < 64; walkIter++) {
			PCHAR pCurrentFilter = (PCHAR)pFilter;
			if (MmIsAddressValid((PVOID)((DWORD64)pFilter + nextFilterOffset))) {
				pFilter = *(PVOID*)((DWORD64)pFilter + nextFilterOffset);
			}
			else {
				DbgMsg("[NIC] pFilter not valid: %p", pFilter);
				pFilter = nullptr;
			}

			PNDIS_IF_BLOCK pNdisIfBlock = nullptr;
			// audit G05: guard the SOURCE before the deref
			if (!MmIsAddressValid((PVOID)(pCurrentFilter + ifBlockOffset))) {
				continue;
			}
			pNdisIfBlock = *(PNDIS_IF_BLOCK*)(pCurrentFilter + ifBlockOffset);
			if (!MmIsAddressValid(pNdisIfBlock)) {
				DbgMsg("[NIC] NDIS block not valid: %p", pNdisIfBlock);
				continue;
			}
			PIF_PHYSICAL_ADDRESS_LH pIfPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->ifPhysAddress);
			PIF_PHYSICAL_ADDRESS_LH pPermanentPhysAddress = (PIF_PHYSICAL_ADDRESS_LH)(&pNdisIfBlock->PermanentPhysAddress);
	
			if (MmIsAddressValid(pIfPhysAddress)) {
				FindFakeNicMac((char*)pIfPhysAddress->Address);
			}
			if (MmIsAddressValid(pPermanentPhysAddress)) {
				FindFakeNicMac((char*)pPermanentPhysAddress->Address);
			}
		}
		spoofedNICs++;
	}

	DbgMsg("[NIC] Spoofed %d network filters", spoofedNICs);

#pragma endregion

#if SPOOF_ENABLE_IRP_INTERCEPTION
#pragma region "ndiswan"

	PNIC_DRIVER nic = &NICs.Drivers[NICs.Length];
	pDeviceObj = IOCTL::GetDevice("\\Device\\ndiswan");
	if (pDeviceObj) {
		nic->DriverObject = pDeviceObj->DriverObject;
		hkSecondaryInfo.pOrigFn = (PVOID*)&nic->Original;
		++NICs.Length;

		if (!EPT::HookExec(pDeviceObj->DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL], NICControl, hkSecondaryInfo)) {
			DbgMsg("[NIC] Failed hooking ndiswan IoDeviceCtrl");
			return false;
		}
		else {
			DbgMsg("[NIC] Hooked ndiswan IoDeviceCtrl");
		}

		ObDereferenceObject(pDeviceObj);
	}
	else {
		DbgMsg("[IOCTL] Could not find ndiswan driver object!");
	}

#pragma endregion

#pragma region "nsi"

	nic = &NSIs.Drivers[NSIs.Length];
	pDeviceObj = IOCTL::GetDevice("\\Device\\nsi");
	if (pDeviceObj) {
		nic->DriverObject = pDeviceObj->DriverObject;
		hkSecondaryInfo.pOrigFn = (PVOID*)&nic->Original;

		++NSIs.Length;
		if (!EPT::HookExec(pDeviceObj->DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL], NsiControl, hkSecondaryInfo)) {
			DbgMsg("[NIC] Failed hooking nsi IoDeviceCtrl");
			return false;
		}
		else {
			DbgMsg("[NIC] Hooked nsi IoDeviceCtrl");
		}

		ObDereferenceObject(pDeviceObj);
	}
	else {
		DbgMsg("[IOCTL] Could not find nsi driver object!");
	}

#pragma endregion

#pragma region "Tcp"

	hkSecondaryInfo.pOrigFn = (PVOID*)&pTcpCtrlOrig;
	pDeviceObj = IOCTL::GetDevice("\\Device\\Tcp");
	pDrivObj = pDeviceObj->DriverObject;

	if (!EPT::HookExec(pDrivObj->MajorFunction[IRP_MJ_DEVICE_CONTROL], TcpControl, hkSecondaryInfo)) {
		DbgMsg("[NIC] Failed hooking nsiproxy IoDeviceCtrl");
		bRes = false;
	}
	else {
		DbgMsg("[NIC] Hooked nsiproxy IoDeviceCtrl");
		bRes = true;
	}
	ObDereferenceObject(pDeviceObj);

#pragma endregion

#pragma region "ScanDeviceList"

	PWCHAR pDeviceNames = nullptr;
	const static GUID GUID_DEVINTERFACE_NET = { 0xcac88484, 0x7515, 0x4c03, { 0x82, 0xe6, 0x71, 0xa8, 0x7a, 0xba, 0xc3, 0x61 } };
	NTSTATUS ntStatus = IoGetDeviceInterfaces(&GUID_DEVINTERFACE_NET, nullptr, DEVICE_INTERFACE_INCLUDE_NONACTIVE, &pDeviceNames);
	if (!NT_SUCCESS(ntStatus)) {
		DbgMsg("[NIC] Failed enumerating net device interfaces: 0x%x", ntStatus);
		return false;
	}

	list<string> netInterfaces;
	while (true) {
		int strLen = wcslen(pDeviceNames);
		if (!strLen)
			break;
		netInterfaces.emplace_back(pDeviceNames);
		pDeviceNames += (strLen)+1;
	}

	for (auto& interface : netInterfaces) {
		PDEVICE_OBJECT pCurrDevObj = IOCTL::GetDeviceFromIName(interface);
		if (!pCurrDevObj) {
			continue;
		}
		DbgMsg("[NIC] Found device interface: %s", interface.c_str());

		nic = &NICs.Drivers[NICs.Length];
		nic->DriverObject = pCurrDevObj->DriverObject;
		hkSecondaryInfo.pOrigFn = (PVOID*)&nic->Original;

		NICs.Length++;
		if (!EPT::HookExec(pCurrDevObj->DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL], NICControl, hkSecondaryInfo)) {
			DbgMsg("[NIC] Failed hooking %s IoDeviceCtrl", interface.c_str());
			NICs.Length--;
		}
		else {
			DbgMsg("[NIC] Hooked %s IoDeviceCtrl", interface.c_str());
		}
	}

#pragma endregion

#endif

#if SPOOF_ENABLE_IRP_INTERCEPTION
	return bRes;
#else
	// data-level only: the NDIS walks + GUID/MAC writes completed
	return true;
#endif
}
