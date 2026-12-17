/* fmaxl: the greater of x and y, a NaN standing for missing data, so the other is the answer (C99
   §7.12.12.2, F.9.9.2); of two zeros, +0. Where long double is binary128 (__ldbl.h) compared as the
   bits' keys; elsewhere long double has double's format and this is fmax. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double fmaxl(long double x, long double y)
{
    union __yalibc_ldbits a, b;

    a.u = __yalibc_lbits(x);
    b.u = __yalibc_lbits(y);
    if (__YALIBC_LISNAN(a.u))
        return y;
    if (__YALIBC_LISNAN(b.u))
        return x;
    return __YALIBC_LKEY(a.u) > __YALIBC_LKEY(b.u) ? x : y;
}
#else
#include "__ldbl_is_dbl.h"

long double fmaxl(long double x, long double y)
{
    return fmax((double)x, (double)y);
}
#endif
