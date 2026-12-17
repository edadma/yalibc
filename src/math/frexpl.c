/* frexpl: x as a fraction in [0.5, 1) times 2^*e, subnormals included; a zero, an infinity or a NaN
   is x itself with *e 0 (C99 §7.12.6.4, F.9.3.4). Where long double is binary128 (__ldbl.h) done on
   the bits as frexp does it; elsewhere long double has double's format and this is frexp. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double frexpl(long double x, int *e)
{
    union __yalibc_ldbits v;
    __yalibc_u128 m;
    int k;

    v.u = __yalibc_lbits(x);
    *e = 0;
    if (!(v.u & __YALIBC_LMAG) || __YALIBC_LFIELD(v.u) == __YALIBC_LEXPMAX)
        return x;
    m = __yalibc_unpackl(v.u, &k);
    *e = k + __YALIBC_LMANT;
    v.u = (v.u & ~__YALIBC_LMAG) | (__yalibc_u128)(__YALIBC_LBIAS - 1) << __YALIBC_LFRAC | (m & __YALIBC_LFRACMASK);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double frexpl(long double x, int *e)
{
    return frexp((double)x, e);
}
#endif
