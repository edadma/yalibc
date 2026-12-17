/* cabsl (C11 §7.3.8.1): the modulus. Where long double is binary128 and the configuration header
   defines __YALIBC_LDBL_MATH_DOUBLE (__complex.h), hypotl of the parts, as cabs is hypot; elsewhere
   long double is binary64 and this is cabs. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double cabsl(long double complex z)
{
    union __yalibc_lcbits c;
    union __yalibc_ldbits x, y;

    c.z = z;
    x.u = c.u[0];
    y.u = c.u[1];
    return hypotl(x.q, y.q);
}
#else
#include "__ldbl_is_dbl.h"

long double cabsl(long double complex z)
{
    return cabs((double complex)z);
}
#endif
