/* csqrtl (C11 §7.3.8.3). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__complex.h), csqrt of z's parts rounded to double; where both parts are
   finite and one lies past double's range, z is scaled by an even power of two 2^-2k that brings the
   larger part near 1 (the smaller may underflow, below the modulus's precision), and each part of
   csqrt's result scaled back by 2^k once into binary128. Elsewhere long double is binary64 and this is
   csqrt. */
#include <complex.h>
#include <errno.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
long double complex csqrtl(long double complex z)
{
    union __yalibc_lcbits c;
    union {
        double complex z;
        double d[2];
    } w;
    int e[2], i, k, saved;

    c.z = z;
    if (__YALIBC_LFIELD(c.u[0]) < __YALIBC_LEXPMAX && __YALIBC_LFIELD(c.u[1]) < __YALIBC_LEXPMAX
        && (__YALIBC_LTINY(c.u[0]) || __YALIBC_LHUGE(c.u[0]) || __YALIBC_LTINY(c.u[1]) || __YALIBC_LHUGE(c.u[1]))
        && ((c.u[0] | c.u[1]) & __YALIBC_LMAG)) {
        k = -40000;
        for (i = 0; i < 2; i++) {
            if (c.u[i] & __YALIBC_LMAG) {
                w.d[i] = __yalibc_qsplit(c.u[i], &e[i]);
                if (e[i] > k)
                    k = e[i];
            } else {
                w.d[i] = __yalibc_qdouble(c.u[i]);
                e[i] = 0;
            }
        }
        k &= ~1;
        saved = errno;
        for (i = 0; i < 2; i++)
            w.d[i] = scalbn(w.d[i], e[i] - k);
        errno = saved;
        w.z = csqrt(w.z);
        for (i = 0; i < 2; i++)
            c.u[i] = __yalibc_qscale(w.d[i], k / 2, 0);
        return c.z;
    }
    return __yalibc_ccall(z, csqrt);
}
#else
#include "__ldbl_is_dbl.h"

long double complex csqrtl(long double complex z)
{
    return csqrt((double complex)z);
}
#endif
