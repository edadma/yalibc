/* log10l: the base-10 logarithm (C99 §7.12.6.8). Where long double is binary128 and the configuration
   header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), log10 of x rounded to double; a positive finite
   x past double's range is d · 2^e by __yalibc_qsplit and the result e log10 2 + log10 d, log10 2
   split so that e times its top part is exact. Elsewhere long double has double's format and this is
   log10. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
#define LOG10_2_HI 0x1.3441350ap-2
#define LOG10_2_LO -0x1.0c0219dc1da99p-39

long double log10l(long double x)
{
    union __yalibc_ldbits v;
    union __yalibc_dbits d;
    int e;

    v.u = __yalibc_lbits(x);
    if ((__YALIBC_LTINY(v.u) || __YALIBC_LHUGE(v.u)) && (v.u & __YALIBC_LMAG) && v.u < __YALIBC_LINF) {
        d.d = __yalibc_qsplit(v.u, &e);
        d.d = e * LOG10_2_HI + (log10(d.d) + e * LOG10_2_LO);
        v.u = __yalibc_dtoq(d.u);
    } else
        v.u = __yalibc_qcall(v.u, log10);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double log10l(long double x)
{
    return log10((double)x);
}
#endif
