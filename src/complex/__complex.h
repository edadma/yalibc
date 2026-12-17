/* What complex.h's members share. */
#ifndef __YALIBC_COMPLEX_INTERNAL_H
#define __YALIBC_COMPLEX_INTERNAL_H

#include <complex.h>
#include <math.h>

/* x^y for a finite nonzero x and a finite y, log x and y log x carried as pairs (__yalibc_cpow_k.c). */
double complex __yalibc_cpow_k(double xr, double xi, double yr, double yi);

/* cosh x cos y + i sinh x sin y (odd 0) or sinh x cos y + i cosh x sin y (odd 1), for finite x and y
   (__yalibc_ccosh_k.c, __yalibc_ccoshf_k.c). */
double complex __yalibc_ccosh_k(double x, double y, int odd);
float complex __yalibc_ccoshf_k(float x, float y, int odd);

/* sqrt(A^2 - a^2) + i acosh A for z = a + ib, finite a, b >= 0, A = (|z + 1| + |z - 1|) / 2: casin z
   is atan2(a, real part) + i imaginary part (__yalibc_casin_k.c). */
double complex __yalibc_casin_k(double a, double b);

#if __YALIBC_LDBL_BINARY128
#include "__ldbl.h"

/* A long double complex and its parts' bits, the real part first, where long double is binary128. */
union __yalibc_lcbits {
    long double complex z;
    __yalibc_u128 u[2];
};

/* Where the configuration header defines __YALIBC_LDBL_MATH_DOUBLE as 1, f at z with each part rounded
   once to double, errno left as it was, each part of its result converted exactly (__yalibc_ccall.c,
   __yalibc_ccall2.c). */
long double complex __yalibc_ccall(long double complex z, double complex (*f)(double complex));
long double complex __yalibc_ccall2(long double complex z, long double complex w,
                                    double complex (*f)(double complex, double complex));
#endif

#endif
