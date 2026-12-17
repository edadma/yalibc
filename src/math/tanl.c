/* tanl: the tangent (C99 §7.12.4.7). Where long double is binary128 and the configuration header
   defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), tan of x rounded to double, a tiny x itself; elsewhere
   long double has double's format and this is tan. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double tanl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    v.u = __YALIBC_LTINY(v.u) ? __yalibc_tinyl(v.u) : __yalibc_qcall(v.u, tan);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double tanl(long double x)
{
    return tan((double)x);
}
#endif
