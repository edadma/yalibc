/* fdiml: x - y when x > y, else +0; a NaN when either is one (C99 §7.12.12.1, F.9.9.1). ERANGE when
   the difference of finite values overflows. Where long double is binary128 (__ldbl.h) compared as the
   bits' keys and subtracted by __yalibc_addl, rounded once; elsewhere long double has double's format
   and this is fdim. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double fdiml(long double x, long double y)
{
    union __yalibc_ldbits a, b;

    a.u = __yalibc_lbits(x);
    b.u = __yalibc_lbits(y);
    if (__YALIBC_LISNAN(a.u) || __YALIBC_LISNAN(b.u)) {
        a.u = (__YALIBC_LISNAN(a.u) ? a.u : b.u) | __YALIBC_LQUIET;
        return a.q;
    }
    if (__YALIBC_LKEY(a.u) <= __YALIBC_LKEY(b.u) || !((a.u | b.u) & __YALIBC_LMAG))
        a.u = 0;
    else
        a.u = __yalibc_addl(a.u, b.u ^ ~__YALIBC_LMAG);
    return a.q;
}
#else
#include "__ldbl_is_dbl.h"

long double fdiml(long double x, long double y)
{
    return fdim((double)x, (double)y);
}
#endif
