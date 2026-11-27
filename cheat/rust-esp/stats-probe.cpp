// HV exit-stats probe: queries VMCALL_GET_INFO and prints the aggregated
// per-reason exit counters, so we can see what actually still exits under
// the reduced build (CPUID native + VMCALL comms + hot-path modules gated).
#include <SharedCheatLibrary\communication.hpp>
#include <cpu.h>
#include <cstdio>
#include <malloc.h>
#include <cstring>

int main() {
    constexpr DWORD64 key = 0xcc717f65b6da49d2;
    if (!CPU::IsHypervOn(key)) {
        printf("[-] hypervisor not running (IsHypervOn false)\n");
        return 1;
    }
    printf("[+] hypervisor running (vmcall probe OK)\n");

    PROC_INFO* p = (PROC_INFO*)_aligned_malloc(sizeof(*p), 0x1000);
    if (!p) return 1;
    DWORD64 cr3 = 0;
    NTSTATUS nt = CPU::CPUIDVmCall(VMCALL_GET_INFO, (ULONG64)p, (ULONG64)&cr3, key);
    printf("GET_INFO: nt=0x%llx total=%llu cycles=%llu\n",
        (unsigned long long)nt,
        (unsigned long long)p->exitTotal,
        (unsigned long long)p->exitCyclesTotal);
    for (int slot = 0; slot < 4; slot++) {
        if (!p->exitCountTop[slot]) break;
        printf("  r%llu(n=%llu,c=%llu)\n",
            (unsigned long long)p->exitReasonTop[slot],
            (unsigned long long)p->exitCountTop[slot],
            (unsigned long long)p->exitCyclesTop[slot]);
    }
    printf("crQual=0x%llu types=[%llu,%llu,%llu,%llu] eptGfn=%llu*%llu\n",
        (unsigned long long)p->exitCrQual,
        (unsigned long long)p->exitCrTypes[0],
        (unsigned long long)p->exitCrTypes[1],
        (unsigned long long)p->exitCrTypes[2],
        (unsigned long long)p->exitCrTypes[3],
        (unsigned long long)p->exitEptGfn,
        (unsigned long long)p->exitEptGfnCount);
    _aligned_free(p);
    return 0;
}
