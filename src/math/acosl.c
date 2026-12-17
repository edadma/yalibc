/* acosl: the arccosine (C99 §7.12.4.1). Where long double is binary128 and the configuration header
   defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), acos of x rounded to double; elsewhere long double has
   double's format and this is acos. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double acosl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    v.u = __yalibc_qcall(v.u, acos);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double acosl(long double x)
{
    return acos((double)x);
}
#endif
