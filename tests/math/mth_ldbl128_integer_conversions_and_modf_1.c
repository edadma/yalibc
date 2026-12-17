#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
static void pe(void) { ps(errno == ERANGE ? "R " : errno == EDOM ? "D " : "0 "); }
static void pl(long long v) { printf("%lld ", v); }

int main(void) {
    static const uint64_t b[][2] = {
        {0x0000000000000000ULL, 0x0000000000000000ULL},
        {0x8000000000000000ULL, 0x0000000000000000ULL},
        {0x0000000000000000ULL, 0x0000000000000001ULL},
        {0x8000000000000000ULL, 0x0000000000000001ULL},
        {0x0000ffffffffffffULL, 0xffffffffffffffffULL},
        {0x0001000000000000ULL, 0x0000000000000000ULL},
        {0x8001000000000000ULL, 0x0000000000000000ULL},
        {0x3ffd000000000000ULL, 0x0000000000000000ULL},
        {0xbffd000000000000ULL, 0x0000000000000000ULL},
        {0x3ffe000000000000ULL, 0x0000000000000000ULL},
        {0xbffe000000000000ULL, 0x0000000000000000ULL},
        {0x3ffdffffffffffffULL, 0xffffffffffffffffULL},
        {0x3ffe000000000000ULL, 0x0000000000000001ULL},
        {0xbffdffffffffffffULL, 0xffffffffffffffffULL},
        {0x3ffe800000000000ULL, 0x0000000000000000ULL},
        {0xbffe800000000000ULL, 0x0000000000000000ULL},
        {0x3ffeffffffffffffULL, 0xffffffffffffffffULL},
        {0x3fff000000000000ULL, 0x0000000000000000ULL},
        {0x3fff000000000000ULL, 0x0000000000000001ULL},
        {0xbfff000000000000ULL, 0x0000000000000000ULL},
        {0x3fff800000000000ULL, 0x0000000000000000ULL},
        {0xbfff800000000000ULL, 0x0000000000000000ULL},
        {0x4000400000000000ULL, 0x0000000000000000ULL},
        {0xc000400000000000ULL, 0x0000000000000000ULL},
        {0x4000c00000000000ULL, 0x0000000000000000ULL},
        {0xc000c00000000000ULL, 0x0000000000000000ULL},
    };
    size_t i;
    long double ip;
    (void)ip;
    for (i = 0; i < sizeof b / sizeof b[0]; i++) {
        long double x = lb(b[i][0], b[i][1]);
        errno = 0; pl(lroundl(x)); pe(); errno = 0; pl(llroundl(x)); pe(); errno = 0; pl(lrintl(x)); pe(); errno = 0; pl(llrintl(x)); pe(); hq(modfl(x, &ip)); hq(ip);
        nl();
    }
    return 0;
}
