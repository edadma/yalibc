/* modfl: x's integral part in *ip and its fractional part as the result, both with x's sign and both
   exact; an infinity is its own integral part with a zero fraction, a NaN both (C99 §7.12.6.12,
   F.9.3.12). Where long double is binary128 (__ldbl.h) done on the bits: the integral part
   __yalibc_integrall's truncation, the fraction the bits below the units place; elsewhere long double
   has double's format and this is modf, the integral part stored through a double of its own. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double modfl(long double x, long double *ip)
{
    union __yalibc_ldbits v, t;
    __yalibc_u128 m;
    int e;

    v.u = __yalibc_lbits(x);
    if (__YALIBC_LISNAN(v.u)) {
        *ip = x;
        return x;
    }
    t.u = __yalibc_integrall(v.u, 0);
    *ip = t.q;
    if (t.u == v.u)
        v.u &= ~__YALIBC_LMAG;
    else if (__YALIBC_LFIELD(v.u) >= __YALIBC_LBIAS) {
        m = __yalibc_unpackl(v.u, &e);
        v.u = __yalibc_packl(m & ((((__yalibc_u128)1) << -e) - 1), e, (int)(v.u >> __YALIBC_LSIGN));
    }
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double modfl(long double x, long double *ip)
{
    double i, f = modf((double)x, &i);

    *ip = i;
    return f;
}
#endif
