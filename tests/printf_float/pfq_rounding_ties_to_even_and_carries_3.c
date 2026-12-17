#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0x40023fd70a3d70a3ULL, 0xd70a3d70a3d70a3dULL);
      printf("[%.2Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.2Le]", v);
      printf("[%.1Le]", v);
      printf("[%.0Le]", v);
      printf("[%Lg]", v);
      printf("[%.2Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%#.2Lg]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x40058ffae147ae14ULL, 0x7ae147ae147ae148ULL);
      printf("[%.2Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.2Le]", v);
      printf("[%.1Le]", v);
      printf("[%.0Le]", v);
      printf("[%Lg]", v);
      printf("[%.2Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%#.2Lg]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3ffee66666666666ULL, 0x6666666666666666ULL);
      printf("[%.2Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.2Le]", v);
      printf("[%.1Le]", v);
      printf("[%.0Le]", v);
      printf("[%Lg]", v);
      printf("[%.2Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%#.2Lg]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3ffefd70a3d70a3dULL, 0x70a3d70a3d70a3d7ULL);
      printf("[%.2Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.2Le]", v);
      printf("[%.1Le]", v);
      printf("[%.0Le]", v);
      printf("[%Lg]", v);
      printf("[%.2Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%#.2Lg]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4002300000000000ULL, 0x0000000000000000ULL);
      printf("[%.2Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.2Le]", v);
      printf("[%.1Le]", v);
      printf("[%.0Le]", v);
      printf("[%Lg]", v);
      printf("[%.2Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%#.2Lg]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x400f869ff3333333ULL, 0x3333333333333333ULL);
      printf("[%.2Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.2Le]", v);
      printf("[%.1Le]", v);
      printf("[%.0Le]", v);
      printf("[%Lg]", v);
      printf("[%.2Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%#.2Lg]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4012e847f0000000ULL, 0x0000000000000000ULL);
      printf("[%.2Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.2Le]", v);
      printf("[%.1Le]", v);
      printf("[%.0Le]", v);
      printf("[%Lg]", v);
      printf("[%.2Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%#.2Lg]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x7ffeae596552b8fdULL, 0xed99d037e3d04b75ULL);
      printf("[%.2Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.2Le]", v);
      printf("[%.1Le]", v);
      printf("[%.0Le]", v);
      printf("[%Lg]", v);
      printf("[%.2Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%#.2Lg]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3ff18e757928e0c9ULL, 0xd9d3458cd20afa2fULL);
      printf("[%.2Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.2Le]", v);
      printf("[%.1Le]", v);
      printf("[%.0Le]", v);
      printf("[%Lg]", v);
      printf("[%.2Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%#.2Lg]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3ff1a36e1334e458ULL, 0xf299ecceeb78181bULL);
      printf("[%.2Lf]", v);
      printf("[%.1Lf]", v);
      printf("[%.0Lf]", v);
      printf("[%.2Le]", v);
      printf("[%.1Le]", v);
      printf("[%.0Le]", v);
      printf("[%Lg]", v);
      printf("[%.2Lg]", v);
      printf("[%.1Lg]", v);
      printf("[%#.2Lg]", v);
      putchar('\n'); }
    return 0;
}
