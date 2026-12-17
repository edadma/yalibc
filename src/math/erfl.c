/* erfl: the error function (C99 §7.12.8.1). Where long double is binary128 and the configuration header
   defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), erf of x rounded to double; a tiny nonzero x, d · 2^e
   by __yalibc_qsplit, is 2x/√π, d · 2/√π scaled once into binary128. Elsewhere long double has
   double's format and this is erf. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
#define TWO_OVER_SQRTPI 0x1.20dd750429b6dp+0

long double erfl(long double x)
{
    union __yalibc_ldbits v;
    double d;
    int e;

    v.u = __yalibc_lbits(x);
    if (__YALIBC_LTINY(v.u) && (v.u & __YALIBC_LMAG)) {
        d = __yalibc_qsplit(v.u, &e);
        v.u = __yalibc_qscale(d * TWO_OVER_SQRTPI, e, 1);
    } else
        v.u = __yalibc_qcall(v.u, erf);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double erfl(long double x)
{
    return erf((double)x);
}
#endif
