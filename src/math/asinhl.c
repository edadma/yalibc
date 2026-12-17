/* asinhl: the inverse hyperbolic sine (C99 §7.12.5.2). Where long double is binary128 and the
   configuration header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), asinh of x rounded to double, a
   tiny x itself; a finite x past double's range ±log 2|x| by __yalibc_qlog. Elsewhere long double has
   double's format and this is asinh. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double asinhl(long double x)
{
    union __yalibc_ldbits v;
    union __yalibc_dbits d;

    v.u = __yalibc_lbits(x);
    if (__YALIBC_LTINY(v.u))
        v.u = __yalibc_tinyl(v.u);
    else if (__YALIBC_LHUGE(v.u) && __YALIBC_LFIELD(v.u) < __YALIBC_LEXPMAX) {
        d.d = __yalibc_qlog(v.u & __YALIBC_LMAG, 1);
        v.u = __yalibc_dtoq(d.u) | (v.u & ~__YALIBC_LMAG);
    } else
        v.u = __yalibc_qcall(v.u, asinh);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double asinhl(long double x)
{
    return asinh((double)x);
}
#endif
