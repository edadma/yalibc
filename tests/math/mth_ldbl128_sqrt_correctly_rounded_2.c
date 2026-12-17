#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
static void pe(void) { ps(errno == ERANGE ? "R " : errno == EDOM ? "D " : "0 "); }
static void pl(long long v) { printf("%lld ", v); }

int main(void) {
    static const uint64_t b[][2] = {
        {0x3f70d30f580dc9c7ULL, 0x87c7e83b2df22038ULL},
        {0x3f70d30f580dc9c7ULL, 0x87c7e83b2df22037ULL},
        {0x3f70d30f580dc9c7ULL, 0x87c7e83b2df22039ULL},
        {0x402792d5d72905e1ULL, 0xec434d5d6c002ba2ULL},
        {0x402792d5d72905e1ULL, 0xec434d5d6c002ba1ULL},
        {0x402792d5d72905e1ULL, 0xec434d5d6c002ba3ULL},
        {0x400a1a758e7104feULL, 0xcfd5ad02989955bfULL},
        {0x400a1a758e7104feULL, 0xcfd5ad02989955beULL},
        {0x400a1a758e7104feULL, 0xcfd5ad02989955c0ULL},
        {0x3f7c560999abd831ULL, 0xdd84af89af5cb404ULL},
        {0x3f7c560999abd831ULL, 0xdd84af89af5cb403ULL},
        {0x3f7c560999abd831ULL, 0xdd84af89af5cb405ULL},
        {0x3f4e4e40f1a2c22dULL, 0xa717bf3c2a335a26ULL},
        {0x3f4e4e40f1a2c22dULL, 0xa717bf3c2a335a25ULL},
        {0x3f4e4e40f1a2c22dULL, 0xa717bf3c2a335a27ULL},
        {0x3fdc958bf08b705eULL, 0xc9d459f219619c96ULL},
        {0x3fdc958bf08b705eULL, 0xc9d459f219619c95ULL},
        {0x3fdc958bf08b705eULL, 0xc9d459f219619c97ULL},
        {0x3fee102e0af192d1ULL, 0x8213dae2ce0229a6ULL},
        {0x3fee102e0af192d1ULL, 0x8213dae2ce0229a5ULL},
        {0x3fee102e0af192d1ULL, 0x8213dae2ce0229a7ULL},
        {0x40631886248b5e43ULL, 0xcf25b780d18f0f32ULL},
        {0x40631886248b5e43ULL, 0xcf25b780d18f0f31ULL},
        {0x40631886248b5e43ULL, 0xcf25b780d18f0f33ULL},
    };
    size_t i;
    long double ip;
    (void)ip;
    for (i = 0; i < sizeof b / sizeof b[0]; i++) {
        long double x = lb(b[i][0], b[i][1]);
        errno = 0; hq(sqrtl(x)); pe();
        nl();
    }
    return 0;
}
