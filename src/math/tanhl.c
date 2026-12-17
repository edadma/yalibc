/* tanhl: the hyperbolic tangent (C99 §7.12.5.6). Where long double is binary128 and the configuration
   header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), tanh of x rounded to double, a tiny x itself;
   elsewhere long double has double's format and this is tanh. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double tanhl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    v.u = __YALIBC_LTINY(v.u) ? __yalibc_tinyl(v.u) : __yalibc_qcall(v.u, tanh);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double tanhl(long double x)
{
    return tanh((double)x);
}
#endif
