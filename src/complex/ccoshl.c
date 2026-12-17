/* ccoshl (C17 §7.3.6.4). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__complex.h), ccosh of z's parts rounded to double; elsewhere long double is
   binary64 and this is ccosh. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double complex ccoshl(long double complex z)
{
    return __yalibc_ccall(z, ccosh);
}
#else
#include "__ldbl_is_dbl.h"

long double complex ccoshl(long double complex z)
{
    return ccosh((double complex)z);
}
#endif
