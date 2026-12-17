/* tgammal: Γ(x) (C99 §7.12.8.4). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), tgamma of x rounded to double; a tiny nonzero x gives 1/x,
   scaled once into binary128, overflowing (ERANGE) as binary128's does. Beyond double's range of
   results, above 171.5 and below -170 where x is not an integer, ±e^lgamma(x) by __yalibc_qexp, with
   Γ's sign (negative where the integer below x is odd) and signgam left as it was, scaled once into
   binary128, so the result overflows (ERANGE) past 1755.5 and underflows toward -1760 as binary128's
   does; from 2000 it is +∞ and to -2000 ±0, each with ERANGE. Elsewhere long double has double's format
   and this is tgamma. */
#include <math.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double tgammal(long double x)
{
    union __yalibc_ldbits v;
    double d, l;
    int e, n, s, neg = 0, field;

    v.u = __yalibc_lbits(x);
    field = __YALIBC_LFIELD(v.u);
    if (__YALIBC_LTINY(v.u) && (v.u & __YALIBC_LMAG)) {
        d = __yalibc_qsplit(v.u, &e);
        v.u = __yalibc_qscale(1 / d, -(long)e, 1);
        return v.q;
    }
    d = __yalibc_qdouble(v.u);
    if (field < __YALIBC_LEXPMAX && (d > 171.5 || (d < -170 && __yalibc_integrall(v.u, 0) != v.u))) {
        if (d < 0) {
            /* x is not an integer, so the units bit of |x| lies in the significand, and the integer
               below x is odd where that bit is 0. */
            neg = !(int)((((v.u & __YALIBC_LFRACMASK) | __YALIBC_LHIDDEN) >> (__YALIBC_LBIAS + __YALIBC_LFRAC - field)) & 1);
            if (d <= -2000) {
                errno = ERANGE;
                v.u = (__yalibc_u128)neg << __YALIBC_LSIGN;
                return v.q;
            }
        } else if (d >= 2000) {
            errno = ERANGE;
            v.u = __YALIBC_LINF;
            return v.q;
        }
        s = signgam;
        l = lgamma(d);
        signgam = s;
        l = __yalibc_qexp(l, 0, &n);
        v.u = __yalibc_qscale(neg ? -l : l, n, 1);
        return v.q;
    }
    v.u = __yalibc_qcall(v.u, tgamma);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double tgammal(long double x)
{
    return tgamma((double)x);
}
#endif
