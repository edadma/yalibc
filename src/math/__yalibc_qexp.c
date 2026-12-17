/* __yalibc_qexp: e^(hi + lo) as d · 2^*n, d in [0.7, 1.5], for the long double functions computed
   through double's past double's range (__ldbl.h): k the nearest integer to hi / log 2, r = hi + lo -
   k log 2 with log 2 split so that k times its top part is exact (Cody and Waite), d = exp(r) and *n
   = k. hi is held within ±20000, past which every e^hi · 2^m a member writes overflows or underflows
   a binary128 as it does at ±20000; an infinite hi is so held, and lo is then ignored. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
#define LN2_HI 0x1.62e42feep-1
#define LN2_LO 0x1.a39ef35793c76p-33
#define INV_LN2 0x1.71547652b82fep+0

double __yalibc_qexp(double hi, double lo, int *n)
{
    long k;

    if (!(hi <= 20000)) {
        hi = 20000;
        lo = 0;
    } else if (!(hi >= -20000)) {
        hi = -20000;
        lo = 0;
    }
    k = (long)(hi * INV_LN2 + (hi < 0 ? -0.5 : 0.5));
    *n = (int)k;
    return exp((hi - (double)k * LN2_HI) - (double)k * LN2_LO + lo);
}
#endif
