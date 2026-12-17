/* exp2l: 2^x (C99 §7.12.6.2). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), exp2 of x rounded to double; from |x| = 512, 2^r · 2^k for k
   the nearest integer and r = x - k, exact, scaled once into binary128, so an integer x is exact and
   the result overflows (ERANGE) from 16384 and underflows below -16494 as binary128's does. Elsewhere
   long double has double's format and this is exp2. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double exp2l(long double x)
{
    union __yalibc_ldbits v;
    double d;
    long k;

    v.q = x;
    if (__YALIBC_LFIELD(v.u) < __YALIBC_LBIAS + 9 || __YALIBC_LFIELD(v.u) == __YALIBC_LEXPMAX)
        v.u = __yalibc_qcall(v.u, exp2);
    else {
        d = __yalibc_qdouble(v.u);
        if (!(d <= 40000))
            d = 40000;
        else if (!(d >= -40000))
            d = -40000;
        k = (long)(d + (d < 0 ? -0.5 : 0.5));
        v.u = __yalibc_qscale(exp2(d - (double)k), k, d != (double)k);
    }
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double exp2l(long double x)
{
    return exp2((double)x);
}
#endif
