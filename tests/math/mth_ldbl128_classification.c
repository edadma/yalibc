#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
int main(void) {
    static const uint64_t b[][2] = {
        {0x0000000000000000ULL, 0x0000000000000000ULL},
        {0x8000000000000000ULL, 0x0000000000000000ULL},
        {0x0000000000000000ULL, 0x0000000000000001ULL},
        {0x8000ffffffffffffULL, 0xffffffffffffffffULL},
        {0x0001000000000000ULL, 0x0000000000000000ULL},
        {0xbfff000000000000ULL, 0x0000000000000000ULL},
        {0x7ffeffffffffffffULL, 0xffffffffffffffffULL},
        {0x7fff000000000000ULL, 0x0000000000000000ULL},
        {0xffff000000000000ULL, 0x0000000000000000ULL},
        {0x7fff800000000000ULL, 0x0000000000000000ULL},
        {0xffff000000000000ULL, 0x0000000000000001ULL},
    };
    int i, j, n = sizeof b / sizeof b[0];
    for (i = 0; i < n; i++) {
        long double x = lb(b[i][0], b[i][1]);
        printf("%d %d %d %d %d %d |", fpclassify(x), isnan(x) != 0, isinf(x) != 0, isfinite(x) != 0, isnormal(x) != 0, signbit(x) != 0);
        for (j = 0; j < n; j++) {
            long double y = lb(b[j][0], b[j][1]);
            printf(" %d%d", islessgreater(x, y) != 0, isunordered(x, y) != 0);
        }
        nl();
    }
    printf("%d %d %d %d %d\n", fpclassify(HUGE_VALL), isinf(-HUGE_VALL) != 0, fpclassify(4.9e-324), fpclassify(1.0f), signbit(-0.0) != 0);
    return 0;
}
