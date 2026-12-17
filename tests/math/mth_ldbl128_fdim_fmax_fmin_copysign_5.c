#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
static void pe(void) { ps(errno == ERANGE ? "R " : errno == EDOM ? "D " : "0 "); }
static void pl(long long v) { printf("%lld ", v); }

int main(void) {
    int quo, e;
    (void)quo; (void)e;
    hq(fabsl(lb(0x0000000000000000ULL, 0x0000000000000000ULL))); nl();
    hq(fabsl(lb(0x8000000000000000ULL, 0x0000000000000000ULL))); nl();
    hq(fabsl(lb(0x0000000000000000ULL, 0x0000000000000001ULL))); nl();
    hq(fabsl(lb(0x0000ffffffffffffULL, 0xffffffffffffffffULL))); nl();
    hq(fabsl(lb(0x0001000000000000ULL, 0x0000000000000000ULL))); nl();
    hq(fabsl(lb(0x3fff000000000000ULL, 0x0000000000000000ULL))); nl();
    hq(fabsl(lb(0xbfff000000000000ULL, 0x0000000000000000ULL))); nl();
    hq(fabsl(lb(0x3fff800000000000ULL, 0x0000000000000000ULL))); nl();
    hq(fabsl(lb(0xc000600000000000ULL, 0x0000000000000000ULL))); nl();
    hq(fabsl(lb(0x43e37e43c8800759ULL, 0xba59c08e14c7cd7bULL))); nl();
    hq(fabsl(lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL))); nl();
    hq(fabsl(lb(0xfffeffffffffffffULL, 0xffffffffffffffffULL))); nl();
    hq(fabsl(lb(0x7fff000000000000ULL, 0x0000000000000000ULL))); nl();
    hq(fabsl(lb(0xffff000000000000ULL, 0x0000000000000000ULL))); nl();
    hq(fabsl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL))); nl();
    hq(fabsl(lb(0xffff800000000000ULL, 0x0000000000000009ULL))); nl();
    hq(nanl("")); hq(nanl("123")); nl();
    return 0;
}
