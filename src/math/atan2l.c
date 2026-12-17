/* atan2l: the angle of (x, y) in [-π, π] (C99 §7.12.4.4). Where long double is binary128 and the
   configuration header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), atan2 of y and x rounded to
   double. Of a finite nonzero y and x > 0 whose quotient is below 2^-59, the quotient of their
   significands rounded to double, scaled once into binary128, is the result, so it stays good to
   double's precision below double's range; otherwise where either lies past double's range both are
   scaled by the same power of two first, which leaves the angle as it is, and a finite one beside an
   infinity is ±1, which leaves Annex F's answer as it is. Elsewhere long double has double's format
   and this is atan2. */
#include <math.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
/* ±1 with the sign of bits u. */
#define ONE(u) (((u) & ~__YALIBC_LMAG) | (__yalibc_u128)__YALIBC_LBIAS << __YALIBC_LFRAC)

long double atan2l(long double y, long double x)
{
    union __yalibc_ldbits a, b;
    union __yalibc_dbits d;
    double my, mx;
    int ey, ex, k, saved, finite_y, finite_x;

    a.u = __yalibc_lbits(y);
    b.u = __yalibc_lbits(x);
    finite_y = __YALIBC_LFIELD(a.u) < __YALIBC_LEXPMAX;
    finite_x = __YALIBC_LFIELD(b.u) < __YALIBC_LEXPMAX;
    if (finite_y && finite_x && (a.u & __YALIBC_LMAG) && (b.u & __YALIBC_LMAG)) {
        my = __yalibc_qsplit(a.u, &ey);
        mx = __yalibc_qsplit(b.u, &ex);
        if (ey - ex < -60 && mx > 0) {
            a.u = __yalibc_qscale(my / mx, (long)ey - ex, 1);
            return a.q;
        }
        if (__YALIBC_LTINY(a.u) || __YALIBC_LHUGE(a.u) || __YALIBC_LTINY(b.u) || __YALIBC_LHUGE(b.u)) {
            k = ey > ex ? ey : ex;
            saved = errno;
            my = scalbn(my, ey - k);
            mx = scalbn(mx, ex - k);
            errno = saved;
            d.d = atan2(my, mx);
            a.u = __yalibc_dtoq(d.u);
            return a.q;
        }
    } else if (finite_y && (b.u & __YALIBC_LMAG) == __YALIBC_LINF)
        a.u = ONE(a.u);
    else if (finite_x && (a.u & __YALIBC_LMAG) == __YALIBC_LINF)
        b.u = ONE(b.u);
    a.u = __yalibc_qcall2(a.u, b.u, atan2);
    return a.q;
}
#else
#include "__ldbl_is_dbl.h"

long double atan2l(long double y, long double x)
{
    return atan2((double)y, (double)x);
}
#endif
