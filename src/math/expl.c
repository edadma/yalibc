/* expl: e^x (C99 §7.12.6.1). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), exp of x rounded to double; from |x| = 512, where double's
   range ends and binary128's does not, __yalibc_qexp's d · 2^n scaled once into binary128, so the
   result overflows (ERANGE) past 11356.5 and underflows below -11355 as binary128's does. Elsewhere
   long double has double's format and this is exp. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double expl(long double x)
{
    union __yalibc_ldbits v;
    double d;
    int n;

    v.q = x;
    if (__YALIBC_LFIELD(v.u) < __YALIBC_LBIAS + 9 || __YALIBC_LFIELD(v.u) == __YALIBC_LEXPMAX)
        v.u = __yalibc_qcall(v.u, exp);
    else {
        d = __yalibc_qexp(__yalibc_qdouble(v.u), 0, &n);
        v.u = __yalibc_qscale(d, n, 1);
    }
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double expl(long double x)
{
    return exp((double)x);
}
#endif
