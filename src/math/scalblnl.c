/* scalblnl: x · 2^n (C99 §7.12.6.13, F.9.3.13). Where long double is binary128 (__ldbl.h) done on the
   bits as scalbln does it: rounded once into the subnormals by __yalibc_packl, ±HUGE_VALL and ERANGE
   past the largest long double, ERANGE for an inexact tiny result, a zero, an infinity or a NaN x
   itself; elsewhere long double has double's format and this is scalbln. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double scalblnl(long double x, long n)
{
    union __yalibc_ldbits v;
    __yalibc_u128 m;
    int e;

    v.u = __yalibc_lbits(x);
    if (!(v.u & __YALIBC_LMAG) || __YALIBC_LFIELD(v.u) == __YALIBC_LEXPMAX)
        return x;
    m = __yalibc_unpackl(v.u, &e);
    /* Past ±40000 every result is an infinity or a zero, as it is at ±40000. */
    if (n > 40000)
        n = 40000;
    if (n < -40000)
        n = -40000;
    v.u = __yalibc_packl(m, e + (int)n, (int)(v.u >> __YALIBC_LSIGN));
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double scalblnl(long double x, long n)
{
    return scalbln((double)x, n);
}
#endif
