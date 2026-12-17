/* log2l: the base-2 logarithm (C99 §7.12.6.10). Where long double is binary128 and the configuration
   header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), log2 of x rounded to double; a positive finite
   x past double's range is d · 2^e by __yalibc_qsplit and the result e + log2 d, so a power of two is
   exact. Elsewhere long double has double's format and this is log2. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double log2l(long double x)
{
    union __yalibc_ldbits v;
    union __yalibc_dbits d;
    int e;

    v.u = __yalibc_lbits(x);
    if ((__YALIBC_LTINY(v.u) || __YALIBC_LHUGE(v.u)) && (v.u & __YALIBC_LMAG) && v.u < __YALIBC_LINF) {
        d.d = __yalibc_qsplit(v.u, &e);
        d.d = e + log2(d.d);
        v.u = __yalibc_dtoq(d.u);
    } else
        v.u = __yalibc_qcall(v.u, log2);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double log2l(long double x)
{
    return log2((double)x);
}
#endif
