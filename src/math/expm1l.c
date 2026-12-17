/* expm1l: e^x - 1 (C99 §7.12.6.3). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), expm1 of x rounded to double, a tiny x itself; from x = 512,
   where the 1 is far below the last bit, e^x as expl computes it. Elsewhere long double has double's
   format and this is expm1. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double expm1l(long double x)
{
    union __yalibc_ldbits v;
    double d;
    int n;

    v.q = x;
    if (__YALIBC_LTINY(v.u))
        v.u = __yalibc_tinyl(v.u);
    else if (__YALIBC_LFIELD(v.u) < __YALIBC_LBIAS + 9 || __YALIBC_LFIELD(v.u) == __YALIBC_LEXPMAX || v.u >> __YALIBC_LSIGN)
        v.u = __yalibc_qcall(v.u, expm1);
    else {
        d = __yalibc_qexp(__yalibc_qdouble(v.u), 0, &n);
        v.u = __yalibc_qscale(d, n, 1);
    }
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double expm1l(long double x)
{
    return expm1((double)x);
}
#endif
