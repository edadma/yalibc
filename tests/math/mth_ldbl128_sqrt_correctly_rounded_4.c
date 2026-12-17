#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
static void pe(void) { ps(errno == ERANGE ? "R " : errno == EDOM ? "D " : "0 "); }
static void pl(long long v) { printf("%lld ", v); }

int main(void) {
    static const uint64_t b[][2] = {
        {0x3f711df713ad9353ULL, 0x1dc913b45fa7b3e9ULL},
        {0x3f711df713ad9353ULL, 0x1dc913b45fa7b3e8ULL},
        {0x3f711df713ad9353ULL, 0x1dc913b45fa7b3eaULL},
        {0x3ffc3fe2360a1e59ULL, 0x345ff6d1182dbf08ULL},
        {0x3ffc3fe2360a1e59ULL, 0x345ff6d1182dbf07ULL},
        {0x3ffc3fe2360a1e59ULL, 0x345ff6d1182dbf09ULL},
        {0x40b47e31c8027d4cULL, 0xdccd087ca8ba2d9aULL},
        {0x40b47e31c8027d4cULL, 0xdccd087ca8ba2d99ULL},
        {0x40b47e31c8027d4cULL, 0xdccd087ca8ba2d9bULL},
        {0x3fc43abd74c08b73ULL, 0x9ed930c2f909bb76ULL},
        {0x3fc43abd74c08b73ULL, 0x9ed930c2f909bb75ULL},
        {0x3fc43abd74c08b73ULL, 0x9ed930c2f909bb77ULL},
        {0x40c10db0ba5b07bdULL, 0x7e74a9329febd4bdULL},
        {0x40c10db0ba5b07bdULL, 0x7e74a9329febd4bcULL},
        {0x40c10db0ba5b07bdULL, 0x7e74a9329febd4beULL},
        {0x3f3f04692523f520ULL, 0x1ff59f291847cfb3ULL},
        {0x3f3f04692523f520ULL, 0x1ff59f291847cfb2ULL},
        {0x3f3f04692523f520ULL, 0x1ff59f291847cfb4ULL},
        {0x40010fb68d7c946cULL, 0x6913add78e352344ULL},
        {0x40010fb68d7c946cULL, 0x6913add78e352343ULL},
        {0x40010fb68d7c946cULL, 0x6913add78e352345ULL},
        {0x3f79a544955c6d16ULL, 0xc3ecb3d52ce79a4fULL},
        {0x3f79a544955c6d16ULL, 0xc3ecb3d52ce79a4eULL},
        {0x3f79a544955c6d16ULL, 0xc3ecb3d52ce79a50ULL},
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
