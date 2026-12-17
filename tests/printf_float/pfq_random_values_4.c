#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0x3f8af4a85a1e96e7ULL, 0xbcc23d016417a0eaULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xf66c29e162b0042cULL, 0x21c1057e2006110bULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xa93463eb53e95f35ULL, 0x140229e6a38188a0ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xe7e1399ed053e6d2ULL, 0xadb94a08e5e34239ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x800060cb8b293813ULL, 0x9643ac4a2786c9a6ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x8000a065de672348ULL, 0xc6291ae522f16cf7ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fcb53d24e128501ULL, 0x9c7cd1a29639617cULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x8b160e77f618f30eULL, 0x7f0d3fcf39842cc5ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    return 0;
}
