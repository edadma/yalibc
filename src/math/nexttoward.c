/* nexttoward: the next double after x toward the long double y; y's value when they are equal (C99
   §7.12.11.4). Where long double is binary128 (__ldbl.h) x is written as a binary128's bits, exactly,
   and compared with y's as their keys, and x's bits are stepped, with no floating arithmetic; a NaN x
   is itself, quiet, and a NaN y its double; ERANGE as nextafter. Elsewhere long double has double's
   format and this is nextafter. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
#include <errno.h>

double nexttoward(double x, long double y)
{
    union __yalibc_dbits v;
    union __yalibc_ldbits w;
    __yalibc_u128 xq;

    v.d = x;
    w.u = __yalibc_lbits(y);
    if (__YALIBC_DFIELD(v.u) == 0x7FF && (v.u & __YALIBC_DFRAC)) {
        v.u |= 0x0008000000000000ull;
        return v.d;
    }
    if (__YALIBC_LISNAN(w.u)) {
        v.u = __yalibc_qtod(w.u);
        return v.d;
    }
    xq = __yalibc_dtoq(v.u);
    if (xq == w.u || !((xq | w.u) & __YALIBC_LMAG)) {
        v.u = __yalibc_qtod(w.u);
        return v.d;
    }
    if (!(v.u << 1))
        v.u = 1 | (unsigned long long)(w.u >> __YALIBC_LSIGN) << 63;
    else if ((__YALIBC_LKEY(xq) < __YALIBC_LKEY(w.u)) == !(v.u >> 63))
        v.u++;
    else
        v.u--;
    if (__YALIBC_DFIELD(v.u) == 0x7FF || !__YALIBC_DFIELD(v.u))
        errno = ERANGE;
    return v.d;
}
#else
#include "__ldbl_is_dbl.h"

double nexttoward(double x, long double y)
{
    return nextafter(x, (double)y);
}
#endif
