// CPUID exit-latency probe: if the hypervisor intercepts CPUID, a tight
// CPUID loop measures ~1000-2000+ cycles/iter; native is ~60-150.
#include <cstdio>
#include <intrin.h>
#include <immintrin.h>

int main() {
    int regs[4] = {};
    unsigned __int64 best_cpuid = ~0ull, best_fence = ~0ull;

    for (int r = 0; r < 9; r++) {
        // warmup
        for (int i = 0; i < 1000; i++) __cpuid(regs, 0);

        unsigned __int64 t0 = __rdtsc();
        for (int i = 0; i < 100000; i++) __cpuid(regs, 0);
        unsigned __int64 t1 = __rdtsc();
        unsigned __int64 d = (t1 - t0) / 100000;
        if (d && d < best_cpuid) best_cpuid = d;

        t0 = __rdtsc();
        for (int i = 0; i < 100000; i++) _mm_lfence();
        t1 = __rdtsc();
        d = (t1 - t0) / 100000;
        if (d && d < best_fence) best_fence = d;
    }
    printf("cpuid: %llu cycles/iter | lfence: %llu cycles/iter | ratio: %.2f\n",
        (unsigned long long)best_cpuid, (unsigned long long)best_fence,
        best_fence ? (double)best_cpuid / (double)best_fence : 0.0);
    printf("(native cpuid ~60-150; intercepted ~1000+; ratio >= 2.75 = VMAware TIMER fail)\n");
    return 0;
}
