/* cargl (C11 §7.3.9.1): the argument. Where long double is binary128 and the configuration header
   defines __YALIBC_LDBL_MATH_DOUBLE (__complex.h), atan2l of the parts, as carg is atan2; elsewhere
   long double is binary64 and this is carg. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double cargl(long double complex z)
{
    union __yalibc_lcbits c;
    union __yalibc_ldbits x, y;

    c.z = z;
    x.u = c.u[0];
    y.u = c.u[1];
    return atan2l(y.q, x.q);
}
#else
#include "__ldbl_is_dbl.h"

long double cargl(long double complex z)
{
    return carg((double complex)z);
}
#endif
