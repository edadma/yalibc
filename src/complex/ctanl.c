/* ctanl (C17 §7.3.5.6). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__complex.h), ctan of z's parts rounded to double; elsewhere long double is
   binary64 and this is ctan. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double complex ctanl(long double complex z)
{
    return __yalibc_ccall(z, ctan);
}
#else
#include "__ldbl_is_dbl.h"

long double complex ctanl(long double complex z)
{
    return ctan((double complex)z);
}
#endif
