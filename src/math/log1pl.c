/* log1pl: log(1 + x) (C99 §7.12.6.9). Where long double is binary128 and the configuration header
   defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), log1p of x rounded to double, a tiny x itself; a finite
   x past double's range, where the 1 is far below its last bit, log x by __yalibc_qlog. Elsewhere long
   double has double's format and this is log1p. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double log1pl(long double x)
{
    union __yalibc_ldbits v;
    union __yalibc_dbits d;

    v.u = __yalibc_lbits(x);
    if (__YALIBC_LTINY(v.u))
        v.u = __yalibc_tinyl(v.u);
    else if (__YALIBC_LHUGE(v.u) && v.u < __YALIBC_LINF) {
        d.d = __yalibc_qlog(v.u, 0);
        v.u = __yalibc_dtoq(d.u);
    } else
        v.u = __yalibc_qcall(v.u, log1p);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double log1pl(long double x)
{
    return log1p((double)x);
}
#endif
