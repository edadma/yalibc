/* casinl (C17 §7.3.5.2). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__complex.h), casin of z's parts rounded to double; elsewhere long double is
   binary64 and this is casin. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double complex casinl(long double complex z)
{
    return __yalibc_ccall(z, casin);
}
#else
#include "__ldbl_is_dbl.h"

long double complex casinl(long double complex z)
{
    return casin((double complex)z);
}
#endif
