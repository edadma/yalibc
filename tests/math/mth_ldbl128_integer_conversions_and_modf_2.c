#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
static void pe(void) { ps(errno == ERANGE ? "R " : errno == EDOM ? "D " : "0 "); }
static void pl(long long v) { printf("%lld ", v); }

int main(void) {
    static const uint64_t b[][2] = {
        {0x40202a05f2000000ULL, 0x0000000000000000ULL},
        {0x400c81cc00000000ULL, 0x0000000000000000ULL},
        {0xc00c81cc00000000ULL, 0x0000000000000000ULL},
        {0x406e000000000000ULL, 0x0000000000000001ULL},
        {0xc06e000000000000ULL, 0x0000000000000001ULL},
        {0x406effffffffffffULL, 0xffffffffffffffffULL},
        {0x406f000000000000ULL, 0x0000000000000001ULL},
        {0x406fffffffffffffULL, 0xffffffffffffffffULL},
        {0x403dffffffffffffULL, 0xfffc000000000000ULL},
        {0x403dffffffffffffULL, 0xfffe000000000000ULL},
        {0x403e000000000000ULL, 0x0000000000000000ULL},
        {0xc03e000000000000ULL, 0x0000000000000000ULL},
        {0xc03e000000000000ULL, 0x0001000000000000ULL},
        {0xc03e000000000000ULL, 0x0002000000000000ULL},
        {0xc03dffffffffffffULL, 0xfffe000000000000ULL},
        {0x403cffffffffffffULL, 0xfffc000000000000ULL},
        {0x406293e5939a08ceULL, 0x9dbd480000000000ULL},
        {0xc06293e5939a08ceULL, 0x9dbd480000000000ULL},
        {0x7ffeffffffffffffULL, 0xffffffffffffffffULL},
        {0xfffeffffffffffffULL, 0xffffffffffffffffULL},
        {0x7fff000000000000ULL, 0x0000000000000000ULL},
        {0xffff000000000000ULL, 0x0000000000000000ULL},
        {0x7fff800000000000ULL, 0x0000000000000000ULL},
        {0xffff800000000000ULL, 0x0000000000000005ULL},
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
