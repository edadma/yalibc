#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
static void pe(void) { ps(errno == ERANGE ? "R " : errno == EDOM ? "D " : "0 "); }
static void pl(long long v) { printf("%lld ", v); }

int main(void) {
    static const uint64_t b[][2] = {
        {0x3fe49269b07e03f1ULL, 0xda815249a65bbe01ULL},
        {0x3fe49269b07e03f1ULL, 0xda815249a65bbe00ULL},
        {0x3fe49269b07e03f1ULL, 0xda815249a65bbe02ULL},
        {0x3fd2e37547e3ed94ULL, 0x4686e09a8636ff9fULL},
        {0x3fd2e37547e3ed94ULL, 0x4686e09a8636ff9eULL},
        {0x3fd2e37547e3ed94ULL, 0x4686e09a8636ffa0ULL},
        {0x3f64476451ac6e21ULL, 0xd60518351ab5b5b3ULL},
        {0x3f64476451ac6e21ULL, 0xd60518351ab5b5b2ULL},
        {0x3f64476451ac6e21ULL, 0xd60518351ab5b5b4ULL},
        {0x3fa741a45c4cb32eULL, 0x8c151b47b2dd4488ULL},
        {0x3fa741a45c4cb32eULL, 0x8c151b47b2dd4487ULL},
        {0x3fa741a45c4cb32eULL, 0x8c151b47b2dd4489ULL},
        {0x3f91397aedafa726ULL, 0x4402d06f2d5b725eULL},
        {0x3f91397aedafa726ULL, 0x4402d06f2d5b725dULL},
        {0x3f91397aedafa726ULL, 0x4402d06f2d5b725fULL},
        {0x3fb3a3432a30ef29ULL, 0x9084d6d9351e848aULL},
        {0x3fb3a3432a30ef29ULL, 0x9084d6d9351e8489ULL},
        {0x3fb3a3432a30ef29ULL, 0x9084d6d9351e848bULL},
        {0x40adaea9a24f5596ULL, 0x25823ac517738022ULL},
        {0x40adaea9a24f5596ULL, 0x25823ac517738021ULL},
        {0x40adaea9a24f5596ULL, 0x25823ac517738023ULL},
        {0x40c3eca5fb7620a9ULL, 0xc82507e9c8e9c622ULL},
        {0x40c3eca5fb7620a9ULL, 0xc82507e9c8e9c621ULL},
        {0x40c3eca5fb7620a9ULL, 0xc82507e9c8e9c623ULL},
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
