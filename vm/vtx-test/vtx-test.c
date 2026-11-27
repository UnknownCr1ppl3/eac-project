#include <ntddk.h>
#include <ntstrsafe.h>

#define MAXULONG64 0xFFFFFFFFFFFFFFFFULL
#define IA32_VMX_BASIC_MSR 0x480
#define IA32_FEATURE_CONTROL_MSR 0x3A

NTSTATUS AsmVmxOn(UINT64* pVmxonPhys);
void AsmVmxOff(void);

static PVOID g_vmxonRegion = NULL;
static BOOLEAN g_vmxOn = FALSE;

void VtxTestUnload(PDRIVER_OBJECT DriverObject) {
    UNREFERENCED_PARAMETER(DriverObject);
    if (g_vmxOn) { AsmVmxOff(); }
    __writecr4(__readcr4() & ~(1ULL << 13));
    if (g_vmxonRegion) MmFreeContiguousMemory(g_vmxonRegion);
}

NTSTATUS VtxTestCore(ULONG cpuIdx) {
    UINT64 featureCtl = __readmsr(IA32_FEATURE_CONTROL_MSR);
    UINT64 vmxBasic = __readmsr(IA32_VMX_BASIC_MSR);
    UINT64 cr4 = __readcr4();
    DbgPrint("[VTX] CPU%lu: FEATURE_CONTROL=0x%llx VMX_BASIC=0x%llx CR4=0x%llx", cpuIdx, featureCtl, vmxBasic, cr4);
    
    *(UINT32*)g_vmxonRegion = (UINT32)vmxBasic;
    __writecr4(cr4 | (1ULL << 13));
    UINT64 vmxonPhys = MmGetPhysicalAddress(g_vmxonRegion).QuadPart;
    DbgPrint("[VTX] CPU%lu: VMXON phys=0x%llx CR4=0x%llx", cpuIdx, vmxonPhys, __readcr4());
    
    NTSTATUS status = AsmVmxOn(&vmxonPhys);
    DbgPrint("[VTX] CPU%lu: VMXON result=0x%x", cpuIdx, status);
    if (status == 0) { g_vmxOn = TRUE; }
    return status;
}

void WriteRegValue(PCWSTR name, ULONG value) {
    HANDLE hKey = NULL;
    OBJECT_ATTRIBUTES oa;
    UNICODE_STRING keyName, valName;
    RtlInitUnicodeString(&keyName, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Services\\VtxTest");
    InitializeObjectAttributes(&oa, &keyName, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);
    if (NT_SUCCESS(ZwOpenKey(&hKey, KEY_SET_VALUE, &oa))) {
        RtlInitUnicodeString(&valName, name);
        ZwSetValueKey(hKey, &valName, 0, REG_DWORD, &value, sizeof(ULONG));
        ZwClose(hKey);
    }
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
    UNREFERENCED_PARAMETER(RegistryPath);
    DbgPrint("[VTX] DriverEntry");

    // Read diagnostics
    UINT64 featureCtl = __readmsr(IA32_FEATURE_CONTROL_MSR);
    UINT64 vmxBasic = __readmsr(IA32_VMX_BASIC_MSR);
    WriteRegValue(L"FeatureControl", (ULONG)(featureCtl & 0xFFFFFFFF));
    WriteRegValue(L"VmxBasic", (ULONG)(vmxBasic & 0xFFFFFFFF));

    PHYSICAL_ADDRESS maxPhys = { 0 };
    maxPhys.QuadPart = MAXULONG64;
    g_vmxonRegion = MmAllocateContiguousMemory(4096, maxPhys);
    if (!g_vmxonRegion) return STATUS_INSUFFICIENT_RESOURCES;
    RtlZeroMemory(g_vmxonRegion, 4096);

    NTSTATUS status = STATUS_SUCCESS;
    ULONG cpuCount = KeQueryActiveProcessorCount(NULL);
    WriteRegValue(L"CpuCount", cpuCount);
    
    for (ULONG i = 0; i < cpuCount; i++) {
        KeSetSystemAffinityThread(1ULL << i);
        NTSTATUS s = VtxTestCore(i);
        WriteRegValue(L"Result", NT_SUCCESS(s) ? 1 : 0);
        if (!NT_SUCCESS(s)) {
            status = s;
            WriteRegValue(L"FailedCpu", i);
            break;
        }
    }
    KeRevertToUserAffinityThread();
    
    WriteRegValue(L"Result", NT_SUCCESS(status) ? 1 : 0);
    WriteRegValue(L"CR4", (ULONG)(__readcr4() & 0xFFFFFFFF));

    DriverObject->DriverUnload = VtxTestUnload;
    return STATUS_SUCCESS;
}
