/* logbl: the unbiased exponent of x, subnormals by their own (C99 §7.12.6.11, F.9.3.11); a zero gives
   -HUGE_VALL with ERANGE, an infinity +HUGE_VALL, and a NaN a NaN. Where long double is binary128
   (__ldbl.h) read from the bits; elsewhere long double has double's format and this is logb. */
#include <math.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double logbl(long double x)
{
    union __yalibc_ldbits v;
    int e;

    v.u = __yalibc_lbits(x);
    if (__YALIBC_LISNAN(v.u))
        return x;
    if (!(v.u & __YALIBC_LMAG)) {
        errno = ERANGE;
        v.u = __YALIBC_LINF | ~__YALIBC_LMAG;
        return v.q;
    }
    if (__YALIBC_LFIELD(v.u) == __YALIBC_LEXPMAX) {
        v.u = __YALIBC_LINF;
        return v.q;
    }
    __yalibc_unpackl(v.u, &e);
    e += __YALIBC_LFRAC;
    v.u = __yalibc_packl((__yalibc_u128)(e < 0 ? -e : e), 0, e < 0);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double logbl(long double x)
{
    return logb((double)x);
}
#endif
