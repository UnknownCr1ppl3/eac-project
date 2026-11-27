#include <cstdio>
#include <intrin.h>

int main() {
    int info[4] = {};
    __cpuidex(info, 1, 0);
    printf("CPUID.1: EAX=%08X EBX=%08X ECX=%08X EDX=%08X\n", info[0], info[1], info[2], info[3]);
    printf("ECX bit31 (hypervisor present) : %d   <- bare metal boot state: 0\n", (info[2] >> 31) & 1);
    printf("ECX bit5  (VMX)                : %d   <- bare metal boot state: 1\n", (info[2] >> 5) & 1);
    printf("ECX bit17 (PCID)               : %d   <- bare metal boot state: 1\n", (info[2] >> 17) & 1);
    printf("ECX bit21 (x2APIC)             : %d   <- bare metal boot state: 1\n", (info[2] >> 21) & 1);
    printf("ECX bit24 (DEADLINE APIC)      : %d   <- bare metal boot state: 1\n", (info[2] >> 24) & 1);
    int hv[4] = {};
    __cpuidex(hv, 'Hypr', 'Chck');
    printf("probe leaf 'Hypr'/'Chck' EAX   : %08X   <- 'Yass'=73736159 answers anyone (pre-key)\n", hv[0]);
    return 0;
}
