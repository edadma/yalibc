/* powl: x^y (C99 §7.12.7.4). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), pow of x and y rounded to double. Whether a finite nonzero y
   is an integer, and an odd one, is read from its own bits: a negative x (but a NaN) to such a y is
   |x|^y, negated for an odd y, and a finite negative x to a y that is not an integer a NaN with EDOM. A
   finite y past double's range, an even integer, is ±DBL_MAX. Where |x| is finite and past double's
   range, or the result is, x = m · 2^e, m in [√½, √2], and x^y = m^y · 2^(e y), e y split exactly by
   fma into its nearest integer n, the scale, and the rest, whose exp2 multiplies pow(m, y); where m^y
   itself leaves double's range, 2^(y log2 m + e y) instead. The result is scaled once into binary128,
   overflowing and underflowing (ERANGE) as binary128's does. Elsewhere long double has double's
   format and this is pow. */
#include <math.h>
#include <float.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
#define SQRT2 0x1.6a09e667f3bcdp+0

/* 0 when the finite nonzero y with bits u is not an integer, 1 when it is an even one, 2 an odd
   one. */
static int kind(__yalibc_u128 u)
{
    int field = __YALIBC_LFIELD(u), shift;
    __yalibc_u128 m;

    if (field < __YALIBC_LBIAS)
        return 0;
    if (field > __YALIBC_LBIAS + __YALIBC_LFRAC)
        return 1;
    m = (u & __YALIBC_LFRACMASK) | __YALIBC_LHIDDEN;
    shift = __YALIBC_LBIAS + __YALIBC_LFRAC - field;
    if (m & (((__yalibc_u128)1 << shift) - 1))
        return 0;
    return (int)((m >> shift) & 1) + 1;
}

/* The nearest integer to t, |t| below 2^52. */
static long nearest(double t)
{
    return (long)(t + (t < 0 ? -0.5 : 0.5));
}

/* x^y for the bits x of a positive finite x and a finite y, past double's range, errno saved as it
   was before; the result is exact only for a normal power of two x and an integral e · y. */
static __yalibc_u128 wide(__yalibc_u128 x, double y, int saved)
{
    double m, p, perr, u, s, t;
    long n;
    int e;

    m = __yalibc_qsplit(x, &e);
    if (m > SQRT2) {
        m *= 0.5;
        e++;
    }
    errno = saved;
    if (e && !(y <= 0x1p20 && y >= -0x1p20))
        return __yalibc_qscale(1.0, (e > 0) == (y > 0) ? 40000 : -40000, 1);
    p = e * y;
    perr = fma((double)e, y, -p);
    u = pow(m, y);
    if (u < 0x1p1000 && u > 0x1p-1000) {
        n = nearest(p);
        t = (p - (double)n) + perr;
        u *= exp2(t);
        errno = saved;
        return __yalibc_qscale(u, n, (x & __YALIBC_LFRACMASK) || t != 0);
    }
    s = y * log2(m);
    t = p + s;
    errno = saved;
    if (!(t <= 40000 && t >= -40000))
        return __yalibc_qscale(1.0, t > 0 ? 40000 : -40000, 1);
    n = nearest(t);
    return __yalibc_qscale(exp2(((p - (double)n) + s) + perr), n, 1);
}

long double powl(long double x, long double y)
{
    union __yalibc_ldbits a, b;
    union __yalibc_dbits r;
    double dy;
    int saved = errno, odd = 0, k;

    a.u = __yalibc_lbits(x);
    b.u = __yalibc_lbits(y);
    if (__YALIBC_LFIELD(b.u) < __YALIBC_LEXPMAX && (b.u & __YALIBC_LMAG)) {
        if ((a.u >> __YALIBC_LSIGN) && !__YALIBC_LISNAN(a.u)) {
            k = kind(b.u);
            if (!k && __YALIBC_LFIELD(a.u) < __YALIBC_LEXPMAX && (a.u & __YALIBC_LMAG)) {
                errno = EDOM;
                a.u = __YALIBC_LNAN;
                return a.q;
            }
            odd = k == 2;
            a.u &= __YALIBC_LMAG;
        }
        dy = __yalibc_qdouble(b.u);
        if (!(dy <= DBL_MAX))
            dy = DBL_MAX;
        else if (!(dy >= -DBL_MAX))
            dy = -DBL_MAX;
        if (__YALIBC_LFIELD(a.u) < __YALIBC_LEXPMAX && (a.u & __YALIBC_LMAG)) {
            if (__YALIBC_LTINY(a.u) || __YALIBC_LHUGE(a.u))
                a.u = wide(a.u, dy, saved);
            else {
                r.d = pow(__yalibc_qdouble(a.u), dy);
                a.u = r.d <= DBL_MAX && r.d >= 0x1p-1000 ? __yalibc_dtoq(r.u) : wide(a.u, dy, saved);
            }
        } else {
            r.d = pow(__yalibc_qdouble(a.u), dy);
            a.u = __yalibc_dtoq(r.u);
        }
    } else
        a.u = __yalibc_qcall2(a.u, b.u, pow);
    a.u |= (__yalibc_u128)odd << __YALIBC_LSIGN;
    return a.q;
}
#else
#include "__ldbl_is_dbl.h"

long double powl(long double x, long double y)
{
    return pow((double)x, (double)y);
}
#endif
