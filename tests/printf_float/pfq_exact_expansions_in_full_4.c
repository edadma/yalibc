#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL);
      printf("[%Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.4932Le]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x7ffeae596552b8fdULL, 0xed99d037e3d04b75ULL);
      printf("[%Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.4932Le]", v);
      putchar('\n'); }
    return 0;
}
