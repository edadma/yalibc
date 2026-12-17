#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    long double a = 1.5L, c = 123.456L, t = 1.0L / 3;
    printf("[%*.*Lf][%-*.*Le][%.*Lg][%*Lf][%.*Lf][%.*Le]\n", 10, 3, c, 12, 2, a, -1, t, -10, a, 0, 2.5L, 2, 9.995L);
    printf("[%Lf][%f][%Le][%e][%La][%a]\n", a, 1.5, c, 123.456, t, 1.0 / 3);
    return 0;
}
