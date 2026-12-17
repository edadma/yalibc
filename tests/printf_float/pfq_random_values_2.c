#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0xc01228058d233693ULL, 0x41af9306a63a0626ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xc038c5ef9aebb3c8ULL, 0x95ec832f246e5377ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x400670da5204cf81ULL, 0x070238a3d745f9fcULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fdc8b335d1e3f8eULL, 0x63d820277ce61f45ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x40094dbe71d983ffULL, 0x5093b7106a8a3622ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xbfd322f04218ac24ULL, 0xe1762e4fb4179fa3ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3ff06f483428df8dULL, 0x14fa0b01628ec018ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x40014d9c15df7b0aULL, 0xa94fcb24428c1811ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xbfd05e2644fed1abULL, 0xfcedaa114ebd315eULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xbfdf3063facae1c0ULL, 0x71d8785717cf700fULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x401d3e3b06a28dd9ULL, 0x8ed79607c1a61774ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fcd4244908b29c6ULL, 0xbee5a67581d5131dULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    return 0;
}
