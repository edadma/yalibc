#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0x3fca9225422717cfULL, 0x49d53f124c9161b2ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xbff38cb2b87fa234ULL, 0x18ca3a058f92d073ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fde75c04b74dcddULL, 0x2a0ea72a5d24f728ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fd7087f7dbd689aULL, 0x0750cea6a2394a61ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x40202008cf51ac7bULL, 0x3973f341d4ead7eeULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4015a0818e56cad0ULL, 0x29427b2bd65657dfULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4032bc80e7431a29ULL, 0xe31bc3e94e0a7184ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xc018bef587adf256ULL, 0xdb130844b041c46dULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x400e9b2d8836dd67ULL, 0x569901d791d5856aULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4038f1b17b6f7cacULL, 0xdf7ecf1098f5bf8bULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fc6c086587bb1b5ULL, 0x31adf2930ca78920ULL);
      printf("[%.36Lg]", v);
      printf("[%Le]", v);
      printf("[%.3Lf]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.10Le]", v);
      printf("[%.40Lf]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fc794d3f9c0db52ULL, 0x7685216e89d5bcb9ULL);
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
