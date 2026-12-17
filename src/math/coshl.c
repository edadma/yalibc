/* coshl: the hyperbolic cosine (C99 §7.12.5.4). Where long double is binary128 and the configuration
   header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), cosh of x rounded to double; from |x| = 512,
   e^|x|/2 by __yalibc_qexp, scaled once into binary128, overflowing (ERANGE) past 11357.2. Elsewhere
   long double has double's format and this is cosh. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double coshl(long double x)
{
    union __yalibc_ldbits v;
    double d;
    int n;

    v.q = x;
    if (__YALIBC_LFIELD(v.u) < __YALIBC_LBIAS + 9 || __YALIBC_LFIELD(v.u) == __YALIBC_LEXPMAX)
        v.u = __yalibc_qcall(v.u, cosh);
    else {
        d = __yalibc_qexp(__yalibc_qdouble(v.u & __YALIBC_LMAG), 0, &n);
        v.u = __yalibc_qscale(d, n - 1L, 1);
    }
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double coshl(long double x)
{
    return cosh((double)x);
}
#endif
