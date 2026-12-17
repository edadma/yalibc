#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0x0001000000000000ULL, 0x0000000000000001ULL);
      printf("[%Le]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.36Lg]", v);
      printf("[%.40Le]", v);
      printf("[%.0Le]", v);
      printf("[%LE]", v);
      printf("[%.3LG]", v);
      printf("[%#.0Le]", v);
      printf("[%-14.3Lg|]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL);
      printf("[%Le]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.36Lg]", v);
      printf("[%.40Le]", v);
      printf("[%.0Le]", v);
      printf("[%LE]", v);
      printf("[%.3LG]", v);
      printf("[%#.0Le]", v);
      printf("[%-14.3Lg|]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x7ffeffffffffffffULL, 0xfffffffffffffffeULL);
      printf("[%Le]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.36Lg]", v);
      printf("[%.40Le]", v);
      printf("[%.0Le]", v);
      printf("[%LE]", v);
      printf("[%.3LG]", v);
      printf("[%#.0Le]", v);
      printf("[%-14.3Lg|]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fff000000000000ULL, 0x0000000000000000ULL);
      printf("[%Le]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.36Lg]", v);
      printf("[%.40Le]", v);
      printf("[%.0Le]", v);
      printf("[%LE]", v);
      printf("[%.3LG]", v);
      printf("[%#.0Le]", v);
      printf("[%-14.3Lg|]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xbfff000000000000ULL, 0x0000000000000000ULL);
      printf("[%Le]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.36Lg]", v);
      printf("[%.40Le]", v);
      printf("[%.0Le]", v);
      printf("[%LE]", v);
      printf("[%.3LG]", v);
      printf("[%#.0Le]", v);
      printf("[%-14.3Lg|]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x7fff000000000000ULL, 0x0000000000000000ULL);
      printf("[%Le]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.36Lg]", v);
      printf("[%.40Le]", v);
      printf("[%.0Le]", v);
      printf("[%LE]", v);
      printf("[%.3LG]", v);
      printf("[%#.0Le]", v);
      printf("[%-14.3Lg|]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xffff000000000000ULL, 0x0000000000000000ULL);
      printf("[%Le]", v);
      printf("[%Lg]", v);
      printf("[%La]", v);
      printf("[%.36Lg]", v);
      printf("[%.40Le]", v);
      printf("[%.0Le]", v);
      printf("[%LE]", v);
      printf("[%.3LG]", v);
      printf("[%#.0Le]", v);
      printf("[%-14.3Lg|]", v);
      putchar('\n'); }
    return 0;
}
