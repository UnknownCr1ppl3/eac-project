#include <cstdio>
#include <intrin.h>

int main() {
    int info[4] = {};
    __cpuidex(info, 1, 0);  // warmup + branch training

    const int N = 64;
    unsigned long long minC = ~0ull, total = 0, maxC = 0;
    unsigned aux = 0;
    for (int i = 0; i < N; i++) {
        unsigned long long t0 = __rdtscp(&aux);
        __cpuidex(info, 1, 0);
        unsigned long long t1 = __rdtscp(&aux);
        unsigned long long d = t1 - t0;
        if (d < minC) minC = d;
        if (d > maxC) maxC = d;
        total += d;
    }
    printf("CPUID cost: min=%llu avg=%llu max=%llu cycles\n", minC, total / N, maxC);
    printf("(bare metal ~60-120; unpatched HV exit ~1200-2500)\n");
    return 0;
}
