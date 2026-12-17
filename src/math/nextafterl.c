/* nextafterl: the next long double after x toward y; y when they are equal, a NaN when either is one
   (C99 §7.12.11.3, F.9.8.3). ERANGE when a finite x steps to an infinity, or the result is subnormal
   or zero. Where long double is binary128 (__ldbl.h) done on the bits, compared as their keys;
   elsewhere long double has double's format and this is nextafter. */
#include <math.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double nextafterl(long double x, long double y)
{
    union __yalibc_ldbits a, b;

    a.u = __yalibc_lbits(x);
    b.u = __yalibc_lbits(y);
    if (__YALIBC_LISNAN(a.u) || __YALIBC_LISNAN(b.u)) {
        a.u = (__YALIBC_LISNAN(a.u) ? a.u : b.u) | __YALIBC_LQUIET;
        return a.q;
    }
    if (a.u == b.u || !((a.u | b.u) & __YALIBC_LMAG))
        return y;
    if (!(a.u & __YALIBC_LMAG))
        a.u = 1 | (b.u & ~__YALIBC_LMAG);
    else if ((__YALIBC_LKEY(a.u) < __YALIBC_LKEY(b.u)) == !(a.u >> __YALIBC_LSIGN))
        a.u++;
    else
        a.u--;
    if (__YALIBC_LFIELD(a.u) == __YALIBC_LEXPMAX || !__YALIBC_LFIELD(a.u))
        errno = ERANGE;
    return a.q;
}
#else
#include "__ldbl_is_dbl.h"

long double nextafterl(long double x, long double y)
{
    return nextafter((double)x, (double)y);
}
#endif
