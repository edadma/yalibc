/* __yalibc_ccall: a long double complex function of one argument computed through its double one, where
   long double is binary128 and the configuration header defines __YALIBC_LDBL_MATH_DOUBLE
   (__complex.h): each part rounded once to double, errno restored after the conversions so that only f
   sets it, f called, and each part of its result converted exactly. No complex arithmetic is done. */
#include <errno.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double complex __yalibc_ccall(long double complex z, double complex (*f)(double complex))
{
    union __yalibc_lcbits c;
    union {
        double complex z;
        unsigned long long u[2];
    } d;
    int saved = errno;

    c.z = z;
    d.u[0] = __yalibc_qtod(c.u[0]);
    d.u[1] = __yalibc_qtod(c.u[1]);
    errno = saved;
    d.z = f(d.z);
    c.u[0] = __yalibc_dtoq(d.u[0]);
    c.u[1] = __yalibc_dtoq(d.u[1]);
    return c.z;
}
#endif
