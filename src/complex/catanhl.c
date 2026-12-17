/* catanhl (C17 §7.3.6.3). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__complex.h), catanh of z's parts rounded to double; elsewhere long double is
   binary64 and this is catanh. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double complex catanhl(long double complex z)
{
    return __yalibc_ccall(z, catanh);
}
#else
#include "__ldbl_is_dbl.h"

long double complex catanhl(long double complex z)
{
    return catanh((double complex)z);
}
#endif
