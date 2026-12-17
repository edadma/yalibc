/* nexttowardf: the next float after x toward the long double y; y's value (as a float) when they are
   equal (C99 §7.12.11.4). y is read as its bits and compared with x's value written as bits of y's
   format — exactly, in integers — and no floating double arithmetic is done: a binary64's, or where
   long double is binary128 (__ldbl.h) a binary128's. ERANGE as nextafterf. */
#include <math.h>
#include <errno.h>
#include "__math.h"
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
float nexttowardf(float x, long double y)
{
    union __yalibc_fbits v;
    union __yalibc_ldbits w;
    __yalibc_u128 xq;
    __yalibc_u32 m;
    int e;

    v.f = x;
    w.u = __yalibc_lbits(y);
    if (x != x || __YALIBC_LISNAN(w.u))
        return NAN;
    if (!(v.u << 1)) {
        if (!(w.u & __YALIBC_LMAG))
            return w.u >> __YALIBC_LSIGN ? -0.0f : 0.0f;
        v.u = 1;
        if (w.u >> __YALIBC_LSIGN)
            v.b[3] |= 0x80;
        errno = ERANGE;
        return v.f;
    }
    if (__YALIBC_FFIELD(v) == 255) {
        xq = __YALIBC_LINF;
    } else {
        m = __yalibc_unpackf(x, &e);
        xq = (__yalibc_u128)(e + 23 + __YALIBC_LBIAS) << __YALIBC_LFRAC | (__yalibc_u128)(m & 0x7FFFFF) << (__YALIBC_LFRAC - 23);
    }
    xq |= (__yalibc_u128)(v.b[3] >> 7) << __YALIBC_LSIGN;
    if (xq == w.u)
        return x;
    if ((__YALIBC_LKEY(xq) < __YALIBC_LKEY(w.u)) == !(v.b[3] & 0x80))
        v.u++;
    else
        v.u--;
    if ((v.u & __YALIBC_FEXP) == __YALIBC_FEXP || !(v.u & __YALIBC_FEXP))
        errno = ERANGE;
    return v.f;
}
#else
#include "__ldbl_is_dbl.h"

/* An unsigned key ordered as the binary64 values whose bits are u (zeros of both signs apart). */
static unsigned long long key(unsigned long long u)
{
    return u >> 63 ? ~u : u | 0x8000000000000000ull;
}

float nexttowardf(float x, long double y)
{
    union __yalibc_fbits v;
    union {
        long double d;
        unsigned long long u;
    } w;
    unsigned long long xd;
    __yalibc_u32 m;
    int e;

    v.f = x;
    w.d = y;
    if (x != x || (w.u << 1) > 0xFFE0000000000000ull)
        return NAN;
    if (!(v.u << 1)) {
        if (!(w.u << 1))
            return w.u >> 63 ? -0.0f : 0.0f;
        v.u = 1;
        if (w.u >> 63)
            v.b[3] |= 0x80;
        errno = ERANGE;
        return v.f;
    }
    if (__YALIBC_FFIELD(v) == 255) {
        xd = 0x7FF0000000000000ull;
    } else {
        m = __yalibc_unpackf(x, &e);
        xd = (unsigned long long)(e + 23 + 1023) << 52 | (unsigned long long)(m & 0x7FFFFF) << 29;
    }
    xd |= (unsigned long long)(v.b[3] >> 7) << 63;
    if (xd == w.u)
        return x;
    if ((key(xd) < key(w.u)) == !(v.b[3] & 0x80))
        v.u++;
    else
        v.u--;
    if ((v.u & __YALIBC_FEXP) == __YALIBC_FEXP || !(v.u & __YALIBC_FEXP))
        errno = ERANGE;
    return v.f;
}
#endif
