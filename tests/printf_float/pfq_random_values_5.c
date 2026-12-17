#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0x915afd36f7534d7fULL, 0x454c9cab936921a2ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x8000b23826a283a4ULL, 0x49b1da07afbb0123ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xaf7ff56e9b401d0dULL, 0xecae632ed4a70f98ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xe66267f74439568aULL, 0x48ebe620bdbc2d91ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x1a64282364c9e32bULL, 0x0b779c38d29dc4deULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x6e7c2c7faa5ea140ULL, 0xf8173ca7b648998fULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x219da88ad274d359ULL, 0x50ea21b05996cef4ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x00003c928723ad46ULL, 0x11af3ece0d60b09dULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    return 0;
}
