#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0xcfaacea45732c14fULL, 0x00316e757034ad32ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x9209ff862ea4d9b4ULL, 0xacabe271182611f3ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x393dbb6e333efa5dULL, 0xd1b9459e8bcea6a8ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x91ae8d3f2a47a41aULL, 0x3a76268f2b8a3fe1ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xef1ea7a822689dfbULL, 0x5e5a74086141cb6eULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x0000d4939087ea50ULL, 0x734af6dded19615fULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xaef227f53ab23fa9ULL, 0x6d9b8312efae8904ULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x0000abd62a68d5d6ULL, 0x064b4c4c6b7841edULL);
      printf("[%.36Lg]", v);
      printf("[%.45Le]", v);
      printf("[%La]", v);
      printf("[%Lg]", v);
      printf("[%.2La]", v);
      putchar('\n'); }
    return 0;
}
