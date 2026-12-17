/* __yalibc_ccall2: a long double complex function of two arguments computed through its double one,
   where long double is binary128 and the configuration header defines __YALIBC_LDBL_MATH_DOUBLE
   (__complex.h): each part of each rounded once to double, errno restored after the conversions so that
   only f sets it, f called, and each part of its result converted exactly. No complex arithmetic is
   done. */
#include <errno.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double complex __yalibc_ccall2(long double complex z, long double complex w,
                                    double complex (*f)(double complex, double complex))
{
    union __yalibc_lcbits c, e;
    union {
        double complex z;
        unsigned long long u[2];
    } a, b;
    int saved = errno;

    c.z = z;
    e.z = w;
    a.u[0] = __yalibc_qtod(c.u[0]);
    a.u[1] = __yalibc_qtod(c.u[1]);
    b.u[0] = __yalibc_qtod(e.u[0]);
    b.u[1] = __yalibc_qtod(e.u[1]);
    errno = saved;
    a.z = f(a.z, b.z);
    c.u[0] = __yalibc_dtoq(a.u[0]);
    c.u[1] = __yalibc_dtoq(a.u[1]);
    return c.z;
}
#endif
