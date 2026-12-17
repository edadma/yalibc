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
        {0x0000000000000000ULL, 0x0000000000000002ULL},
        {0x0000000000000000ULL, 0x0000000000000004ULL},
        {0x0000ffffffffffffULL, 0xffffffffffffffffULL},
        {0x0001000000000000ULL, 0x0000000000000000ULL},
        {0x3fff000000000000ULL, 0x0000000000000000ULL},
        {0x4000000000000000ULL, 0x0000000000000000ULL},
        {0x4001000000000000ULL, 0x0000000000000000ULL},
        {0x3ffd000000000000ULL, 0x0000000000000000ULL},
        {0x7ffeffffffffffffULL, 0xffffffffffffffffULL},
        {0x7fff000000000000ULL, 0x0000000000000000ULL},
        {0xffff000000000000ULL, 0x0000000000000000ULL},
        {0x7fff800000000000ULL, 0x0000000000000000ULL},
        {0xffff000000000000ULL, 0x0000000000000001ULL},
        {0xbfff000000000000ULL, 0x0000000000000000ULL},
        {0x8000000000000000ULL, 0x0000000000000001ULL},
        {0x73e6a3750647fcabULL, 0x18c21ab905450cc3ULL},
        {0x0c17387ae70c9e70ULL, 0x0b8049732d11a23dULL},
        {0x4002200000000000ULL, 0x0000000000000000ULL},
        {0x401a22ad96200000ULL, 0x0000000000000000ULL},
        {0x406effffffffffffULL, 0xfc00000000000002ULL},
        {0x406e000000000000ULL, 0x015dbc793f5aa7b2ULL},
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
