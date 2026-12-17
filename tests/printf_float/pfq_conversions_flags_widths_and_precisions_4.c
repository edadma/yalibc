#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

int main(void) {
    { volatile long double v = lb(0x3fff800000000000ULL, 0x0000000000000000ULL);
      printf("[%12Lf]", v);
      printf("[%-12Lf|]", v);
      printf("[%012Lf]", v);
      printf("[%+012.3Lf]", v);
      printf("[% 012.3Le]", v);
      printf("[%-+15.4Le]", v);
      printf("[%015Lg]", v);
      printf("[%#015.3Lg]", v);
      printf("[%40La]", v);
      printf("[%-40LA|]", v);
      printf("[%040La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0xbffb999999999999ULL, 0x999999999999999aULL);
      printf("[%12Lf]", v);
      printf("[%-12Lf|]", v);
      printf("[%012Lf]", v);
      printf("[%+012.3Lf]", v);
      printf("[% 012.3Le]", v);
      printf("[%-+15.4Le]", v);
      printf("[%015Lg]", v);
      printf("[%#015.3Lg]", v);
      printf("[%40La]", v);
      printf("[%-40LA|]", v);
      printf("[%040La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4005edd2f1a9fbe7ULL, 0x6c8b4395810624ddULL);
      printf("[%12Lf]", v);
      printf("[%-12Lf|]", v);
      printf("[%012Lf]", v);
      printf("[%+012.3Lf]", v);
      printf("[% 012.3Le]", v);
      printf("[%-+15.4Le]", v);
      printf("[%015Lg]", v);
      printf("[%#015.3Lg]", v);
      printf("[%40La]", v);
      printf("[%-40LA|]", v);
      printf("[%040La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3fee4f8b588e368fULL, 0x08461f9f01b866e4ULL);
      printf("[%12Lf]", v);
      printf("[%-12Lf|]", v);
      printf("[%012Lf]", v);
      printf("[%+012.3Lf]", v);
      printf("[% 012.3Le]", v);
      printf("[%-+15.4Le]", v);
      printf("[%015Lg]", v);
      printf("[%#015.3Lg]", v);
      printf("[%40La]", v);
      printf("[%-40LA|]", v);
      printf("[%040La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x0000000000000000ULL, 0x0000000000000000ULL);
      printf("[%12Lf]", v);
      printf("[%-12Lf|]", v);
      printf("[%012Lf]", v);
      printf("[%+012.3Lf]", v);
      printf("[% 012.3Le]", v);
      printf("[%-+15.4Le]", v);
      printf("[%015Lg]", v);
      printf("[%#015.3Lg]", v);
      printf("[%40La]", v);
      printf("[%-40LA|]", v);
      printf("[%040La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x8000000000000000ULL, 0x0000000000000000ULL);
      printf("[%12Lf]", v);
      printf("[%-12Lf|]", v);
      printf("[%012Lf]", v);
      printf("[%+012.3Lf]", v);
      printf("[% 012.3Le]", v);
      printf("[%-+15.4Le]", v);
      printf("[%015Lg]", v);
      printf("[%#015.3Lg]", v);
      printf("[%40La]", v);
      printf("[%-40LA|]", v);
      printf("[%040La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x4006fe0000000000ULL, 0x0000000000000000ULL);
      printf("[%12Lf]", v);
      printf("[%-12Lf|]", v);
      printf("[%012Lf]", v);
      printf("[%+012.3Lf]", v);
      printf("[% 012.3Le]", v);
      printf("[%-+15.4Le]", v);
      printf("[%015Lg]", v);
      printf("[%#015.3Lg]", v);
      printf("[%40La]", v);
      printf("[%-40LA|]", v);
      printf("[%040La]", v);
      putchar('\n'); }
    { volatile long double v = lb(0x3ffd555555555555ULL, 0x5555555555555555ULL);
      printf("[%12Lf]", v);
      printf("[%-12Lf|]", v);
      printf("[%012Lf]", v);
      printf("[%+012.3Lf]", v);
      printf("[% 012.3Le]", v);
      printf("[%-+15.4Le]", v);
      printf("[%015Lg]", v);
      printf("[%#015.3Lg]", v);
      printf("[%40La]", v);
      printf("[%-40LA|]", v);
      printf("[%040La]", v);
      putchar('\n'); }
    return 0;
}
