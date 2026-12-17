#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0x3fff800000000000ULL, 0x0000000000000000ULL);
      printf("[%#Lf]", v);
      printf("[%#.0Lf]", v);
      printf("[%#Le]", v);
      printf("[%#.0Le]", v);
      printf("[%#Lg]", v);
      printf("[%#.0Lg]", v);
      printf("[%#.3Lg]", v);
      printf("[%#La]", v);
      printf("[%#.0La]", v);
      printf("[%+Lf]", v);
      printf("[% Le]", v);
      printf("[%+La]", v);
      printf("[% La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xbffb999999999999ULL, 0x999999999999999aULL);
      printf("[%#Lf]", v);
      printf("[%#.0Lf]", v);
      printf("[%#Le]", v);
      printf("[%#.0Le]", v);
      printf("[%#Lg]", v);
      printf("[%#.0Lg]", v);
      printf("[%#.3Lg]", v);
      printf("[%#La]", v);
      printf("[%#.0La]", v);
      printf("[%+Lf]", v);
      printf("[% Le]", v);
      printf("[%+La]", v);
      printf("[% La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4005edd2f1a9fbe7ULL, 0x6c8b4395810624ddULL);
      printf("[%#Lf]", v);
      printf("[%#.0Lf]", v);
      printf("[%#Le]", v);
      printf("[%#.0Le]", v);
      printf("[%#Lg]", v);
      printf("[%#.0Lg]", v);
      printf("[%#.3Lg]", v);
      printf("[%#La]", v);
      printf("[%#.0La]", v);
      printf("[%+Lf]", v);
      printf("[% Le]", v);
      printf("[%+La]", v);
      printf("[% La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fee4f8b588e368fULL, 0x08461f9f01b866e4ULL);
      printf("[%#Lf]", v);
      printf("[%#.0Lf]", v);
      printf("[%#Le]", v);
      printf("[%#.0Le]", v);
      printf("[%#Lg]", v);
      printf("[%#.0Lg]", v);
      printf("[%#.3Lg]", v);
      printf("[%#La]", v);
      printf("[%#.0La]", v);
      printf("[%+Lf]", v);
      printf("[% Le]", v);
      printf("[%+La]", v);
      printf("[% La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x0000000000000000ULL, 0x0000000000000000ULL);
      printf("[%#Lf]", v);
      printf("[%#.0Lf]", v);
      printf("[%#Le]", v);
      printf("[%#.0Le]", v);
      printf("[%#Lg]", v);
      printf("[%#.0Lg]", v);
      printf("[%#.3Lg]", v);
      printf("[%#La]", v);
      printf("[%#.0La]", v);
      printf("[%+Lf]", v);
      printf("[% Le]", v);
      printf("[%+La]", v);
      printf("[% La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x8000000000000000ULL, 0x0000000000000000ULL);
      printf("[%#Lf]", v);
      printf("[%#.0Lf]", v);
      printf("[%#Le]", v);
      printf("[%#.0Le]", v);
      printf("[%#Lg]", v);
      printf("[%#.0Lg]", v);
      printf("[%#.3Lg]", v);
      printf("[%#La]", v);
      printf("[%#.0La]", v);
      printf("[%+Lf]", v);
      printf("[% Le]", v);
      printf("[%+La]", v);
      printf("[% La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4006fe0000000000ULL, 0x0000000000000000ULL);
      printf("[%#Lf]", v);
      printf("[%#.0Lf]", v);
      printf("[%#Le]", v);
      printf("[%#.0Le]", v);
      printf("[%#Lg]", v);
      printf("[%#.0Lg]", v);
      printf("[%#.3Lg]", v);
      printf("[%#La]", v);
      printf("[%#.0La]", v);
      printf("[%+Lf]", v);
      printf("[% Le]", v);
      printf("[%+La]", v);
      printf("[% La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3ffd555555555555ULL, 0x5555555555555555ULL);
      printf("[%#Lf]", v);
      printf("[%#.0Lf]", v);
      printf("[%#Le]", v);
      printf("[%#.0Le]", v);
      printf("[%#Lg]", v);
      printf("[%#.0Lg]", v);
      printf("[%#.3Lg]", v);
      printf("[%#La]", v);
      printf("[%#.0La]", v);
      printf("[%+Lf]", v);
      printf("[% Le]", v);
      printf("[%+La]", v);
      printf("[% La]", v);
      putchar('\n'); }
    return 0;
}
