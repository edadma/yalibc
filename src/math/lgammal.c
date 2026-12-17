/* lgammal: log |Γ(x)| (C99 §7.12.8.3), signgam left the sign of Γ(x) as lgamma leaves it. Where long
   double is binary128 and the configuration header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), lgamma
   of x rounded to double; a tiny nonzero x gives -log |x| by __yalibc_qlog; a finite x past double's
   range gives x (log x - 1), scaled once into binary128 and overflowing (ERANGE) as binary128's does,
   or where it is negative, an integer, +∞ with ERANGE (a pole). Elsewhere long double has double's
   format and this is lgamma. */
#include <math.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double lgammal(long double x)
{
    union __yalibc_ldbits v;
    union __yalibc_dbits d;
    double m;
    int e;

    v.u = __yalibc_lbits(x);
    if (__YALIBC_LTINY(v.u) && (v.u & __YALIBC_LMAG)) {
        signgam = v.u >> __YALIBC_LSIGN ? -1 : 1;
        d.d = -__yalibc_qlog(v.u & __YALIBC_LMAG, 0);
        v.u = __yalibc_dtoq(d.u);
    } else if (__YALIBC_LHUGE(v.u) && __YALIBC_LFIELD(v.u) < __YALIBC_LEXPMAX) {
        signgam = 1;
        if (v.u >> __YALIBC_LSIGN) {
            errno = ERANGE;
            v.u = __YALIBC_LINF;
        } else {
            d.d = __yalibc_qlog(v.u, 0) - 1;
            m = __yalibc_qsplit(v.u, &e);
            v.u = __yalibc_qscale(m * d.d, e, 1);
        }
    } else
        v.u = __yalibc_qcall(v.u, lgamma);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double lgammal(long double x)
{
    return lgamma((double)x);
}
#endif
