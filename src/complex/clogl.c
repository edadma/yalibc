/* clogl (C11 §7.3.7.2). Where long double is binary128 and the configuration header defines
   __YALIBC_LDBL_MATH_DOUBLE (__complex.h), clog of z's parts rounded to double; where both parts are
   finite and one lies past double's range, z is scaled by the power of two 2^-k that brings the larger
   part near 1 (the smaller may underflow, below the modulus's precision), and k log 2 added to clog's
   real part, log 2 split so that k times its top part is exact. Elsewhere long double is binary64 and
   this is clog. */
#include <complex.h>
#include <errno.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
#define LN2_HI 0x1.62e42feep-1
#define LN2_LO 0x1.a39ef35793c76p-33

long double complex clogl(long double complex z)
{
    union __yalibc_lcbits c;
    union {
        double complex z;
        double d[2];
        unsigned long long u[2];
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
        saved = errno;
        for (i = 0; i < 2; i++)
            w.d[i] = scalbn(w.d[i], e[i] - k);
        errno = saved;
        w.z = clog(w.z);
        w.d[0] = k * LN2_HI + (w.d[0] + k * LN2_LO);
        c.u[0] = __yalibc_dtoq(w.u[0]);
        c.u[1] = __yalibc_dtoq(w.u[1]);
        return c.z;
    }
    return __yalibc_ccall(z, clog);
}
#else
#include "__ldbl_is_dbl.h"

long double complex clogl(long double complex z)
{
    return clog((double complex)z);
}
#endif
