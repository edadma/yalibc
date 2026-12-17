/* cexpl (C11 §7.3.7.1). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__complex.h), cexp of z's parts rounded to double; for a finite real part
   x from |x| = 512 and a finite imaginary part y, e^x is d · 2^n by __yalibc_qexp and each part,
   d cos y and d sin y, scaled once into binary128, so a part overflows (ERANGE) or underflows as
   binary128's does and a zero y gives a zero of its sign. Elsewhere long double is binary64 and this is
   cexp. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double complex cexpl(long double complex z)
{
    union __yalibc_lcbits c;
    double d, y;
    int n;

    c.z = z;
    if (__YALIBC_LFIELD(c.u[0]) >= __YALIBC_LBIAS + 9 && __YALIBC_LFIELD(c.u[0]) < __YALIBC_LEXPMAX
        && __YALIBC_LFIELD(c.u[1]) < __YALIBC_LEXPMAX) {
        d = __yalibc_qexp(__yalibc_qdouble(c.u[0]), 0, &n);
        y = __yalibc_qdouble(c.u[1]);
        c.u[0] = __yalibc_qscale(d * cos(y), n, 1);
        c.u[1] = __yalibc_qscale(d * sin(y), n, 1);
        return c.z;
    }
    return __yalibc_ccall(z, cexp);
}
#else
#include "__ldbl_is_dbl.h"

long double complex cexpl(long double complex z)
{
    return cexp((double complex)z);
}
#endif
