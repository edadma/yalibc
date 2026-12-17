/* acoshl: the inverse hyperbolic cosine (C99 §7.12.5.1). Where long double is binary128 and the
   configuration header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), acosh of x rounded to double; a
   positive finite x past double's range log 2x by __yalibc_qlog. Elsewhere long double has double's
   format and this is acosh. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double acoshl(long double x)
{
    union __yalibc_ldbits v;
    union __yalibc_dbits d;

    v.u = __yalibc_lbits(x);
    if (__YALIBC_LHUGE(v.u) && v.u < __YALIBC_LINF) {
        d.d = __yalibc_qlog(v.u, 1);
        v.u = __yalibc_dtoq(d.u);
    } else
        v.u = __yalibc_qcall(v.u, acosh);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double acoshl(long double x)
{
    return acosh((double)x);
}
#endif
