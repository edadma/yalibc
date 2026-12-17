#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0x3ffe000000000000ULL, 0x0000000000000000ULL);
      printf("[%.0Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.2Lf]", v);
      printf("[%.0Le]", v);
      printf("[%.1Le]", v);
      printf("[%.3Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%.36Lg]", v);
      printf("[%.34Le]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fff800000000000ULL, 0x0000000000000000ULL);
      printf("[%.0Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.2Lf]", v);
      printf("[%.0Le]", v);
      printf("[%.1Le]", v);
      printf("[%.3Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%.36Lg]", v);
      printf("[%.34Le]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4000400000000000ULL, 0x0000000000000000ULL);
      printf("[%.0Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.2Lf]", v);
      printf("[%.0Le]", v);
      printf("[%.1Le]", v);
      printf("[%.3Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%.36Lg]", v);
      printf("[%.34Le]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4000c00000000000ULL, 0x0000000000000000ULL);
      printf("[%.0Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.2Lf]", v);
      printf("[%.0Le]", v);
      printf("[%.1Le]", v);
      printf("[%.3Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%.36Lg]", v);
      printf("[%.34Le]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xc000400000000000ULL, 0x0000000000000000ULL);
      printf("[%.0Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.2Lf]", v);
      printf("[%.0Le]", v);
      printf("[%.1Le]", v);
      printf("[%.3Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%.36Lg]", v);
      printf("[%.34Le]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3ffc000000000000ULL, 0x0000000000000000ULL);
      printf("[%.0Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.2Lf]", v);
      printf("[%.0Le]", v);
      printf("[%.1Le]", v);
      printf("[%.3Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%.36Lg]", v);
      printf("[%.34Le]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3ffd800000000000ULL, 0x0000000000000000ULL);
      printf("[%.0Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.2Lf]", v);
      printf("[%.0Le]", v);
      printf("[%.1Le]", v);
      printf("[%.3Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%.36Lg]", v);
      printf("[%.34Le]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4002300000000000ULL, 0x0000000000000000ULL);
      printf("[%.0Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.2Lf]", v);
      printf("[%.0Le]", v);
      printf("[%.1Le]", v);
      printf("[%.3Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%.36Lg]", v);
      printf("[%.34Le]", v);
      putchar('\n'); }
    return 0;
}
