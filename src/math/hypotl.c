/* hypotl: sqrt(x^2 + y^2) (C99 §7.12.7.3). Where long double is binary128 and the configuration header
   defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), hypot of x and y rounded to double; where either is
   finite and past double's range both are scaled by the power of two that brings the larger near 1,
   and the result scaled back once into binary128, overflowing (ERANGE) as binary128's does; hypot(x,
   ±0) is |x| exactly. Elsewhere long double has double's format and this is hypot. */
#include <math.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double hypotl(long double x, long double y)
{
    union __yalibc_ldbits a, b;
    double mx, my;
    int ex, ey, k, saved;

    a.u = __yalibc_lbits(x);
    b.u = __yalibc_lbits(y);
    if (__YALIBC_LFIELD(a.u) < __YALIBC_LEXPMAX && __YALIBC_LFIELD(b.u) < __YALIBC_LEXPMAX
        && (__YALIBC_LTINY(a.u) || __YALIBC_LHUGE(a.u) || __YALIBC_LTINY(b.u) || __YALIBC_LHUGE(b.u))) {
        if (!(a.u & __YALIBC_LMAG) || !(b.u & __YALIBC_LMAG)) {
            a.u = (a.u | b.u) & __YALIBC_LMAG;
            return a.q;
        }
        mx = __yalibc_qsplit(a.u, &ex);
        my = __yalibc_qsplit(b.u, &ey);
        k = ex > ey ? ex : ey;
        saved = errno;
        mx = scalbn(mx, ex - k);
        my = scalbn(my, ey - k);
        errno = saved;
        a.u = __yalibc_qscale(hypot(mx, my), k, 0);
        return a.q;
    }
    a.u = __yalibc_qcall2(a.u, b.u, hypot);
    return a.q;
}
#else
#include "__ldbl_is_dbl.h"

long double hypotl(long double x, long double y)
{
    return hypot((double)x, (double)y);
}
#endif
