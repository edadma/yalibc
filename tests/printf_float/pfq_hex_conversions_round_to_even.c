#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0x3fff800000000000ULL, 0x0000000000000000ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4000400000000000ULL, 0x0000000000000000ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4000800000000000ULL, 0x0000000000000000ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fff400000000000ULL, 0x0000000000000000ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fffc00000000000ULL, 0x0000000000000000ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fff180000000000ULL, 0x0000000000000000ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fff280000000000ULL, 0x0000000000000000ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fff000000000000ULL, 0x0000000000000009ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fff000000000000ULL, 0x0000000000000008ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fff000000000000ULL, 0x0000000000000018ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fffffffffffffffULL, 0xffffffffffffffffULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x0000000000000000ULL, 0x0000000000000001ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x0000000000000000ULL, 0x0000000000000003ULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x0000ffffffffffffULL, 0xffffffffffffffffULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL);
      printf("[%.0La]", v);
      printf("[%.1La]", v);
      printf("[%.27La]", v);
      printf("[%.26La]", v);
      printf("[%La]", v);
      printf("[%.2LA]", v);
      printf("[%#.0La]", v);
      putchar('\n'); }
    return 0;
}
