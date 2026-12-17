/* cpowl (C11 §7.3.8.2). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__complex.h), cpow of x's and y's parts rounded to double; elsewhere long
   double is binary64 and this is cpow. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double complex cpowl(long double complex x, long double complex y)
{
    return __yalibc_ccall2(x, y, cpow);
}
#else
#include "__ldbl_is_dbl.h"

long double complex cpowl(long double complex x, long double complex y)
{
    return cpow((double complex)x, (double complex)y);
}
#endif
