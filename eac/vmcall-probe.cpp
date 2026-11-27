#include <cstdio>
#include <Windows.h>
#include <intrin.h>

// measures the guest-visible cost of a wrong-key VMCALL (-> #UD).
// bare metal: exception delivery only. unpatched HV: + full VM-exit cost.
int main() {
    unsigned char stub[] = { 0x0F, 0x01, 0xC1, 0xC3 };  // vmcall; ret
    void* exec = VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    memcpy(exec, stub, sizeof(stub));
    auto vmcall = (void(*)())exec;

    const int N = 64;
    unsigned long long minC = ~0ull, total = 0;
    unsigned aux = 0;
    for (int i = 0; i < N; i++) {
        unsigned long long t0 = __rdtscp(&aux);
        __try {
            vmcall();
        }
        __except (1) {
        }
        unsigned long long t1 = __rdtscp(&aux);
        unsigned long long d = t1 - t0;
        if (d < minC) minC = d;
        total += d;
    }
    printf("VMCALL(#UD) cost: min=%llu avg=%llu cycles\n", minC, total / N);
    printf("(bare metal = exception delivery only; unpatched HV adds ~1500)\n");
    return 0;
}
