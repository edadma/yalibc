/* cbrtl: the real cube root (C99 §7.12.7.1). Where long double is binary128 and the configuration
   header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), cbrt of x rounded to double; a finite nonzero x
   past double's range is d · 2^(3q + r) by __yalibc_qsplit, r 0 to 2, and the result cbrt(d · 2^r)
   scaled by 2^q, exactly. Elsewhere long double has double's format and this is cbrt. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double cbrtl(long double x)
{
    union __yalibc_ldbits v;
    double d;
    int e, q;

    v.u = __yalibc_lbits(x);
    if ((__YALIBC_LTINY(v.u) || __YALIBC_LHUGE(v.u)) && (v.u & __YALIBC_LMAG) && __YALIBC_LFIELD(v.u) < __YALIBC_LEXPMAX) {
        d = __yalibc_qsplit(v.u, &e);
        q = (e < 0 ? e - 2 : e) / 3;
        v.u = __yalibc_qscale(cbrt(d * (double)(1 << (e - 3 * q))), q, 0);
    } else
        v.u = __yalibc_qcall(v.u, cbrt);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double cbrtl(long double x)
{
    return cbrt((double)x);
}
#endif
