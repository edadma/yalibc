/* logl: the natural logarithm (C99 §7.12.6.7). Where long double is binary128 and the configuration
   header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), log of x rounded to double; a positive finite x
   past double's range by __yalibc_qlog. Elsewhere long double has double's format and this is log. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double logl(long double x)
{
    union __yalibc_ldbits v;
    union __yalibc_dbits d;

    v.u = __yalibc_lbits(x);
    if ((__YALIBC_LTINY(v.u) || __YALIBC_LHUGE(v.u)) && (v.u & __YALIBC_LMAG) && v.u < __YALIBC_LINF) {
        d.d = __yalibc_qlog(v.u, 0);
        v.u = __yalibc_dtoq(d.u);
    } else
        v.u = __yalibc_qcall(v.u, log);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double logl(long double x)
{
    return log((double)x);
}
#endif
