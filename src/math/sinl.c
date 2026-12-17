/* sinl: the sine (C99 §7.12.4.6). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), sin of x rounded to double, a tiny x itself; elsewhere long
   double has double's format and this is sin. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double sinl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    v.u = __YALIBC_LTINY(v.u) ? __yalibc_tinyl(v.u) : __yalibc_qcall(v.u, sin);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double sinl(long double x)
{
    return sin((double)x);
}
#endif
