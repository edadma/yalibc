/* cprojl (C11 §7.3.9.5): z itself, but a value with an infinite part — whatever the other, a NaN
   included — is the one point at infinity, +∞ + i0 with the imaginary part's sign. Where long double is
   binary128 (__complex.h) done on the bits; elsewhere long double is binary64 and this is cproj. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128
long double complex cprojl(long double complex z)
{
    union __yalibc_lcbits c;

    c.z = z;
    if ((c.u[0] & __YALIBC_LMAG) == __YALIBC_LINF || (c.u[1] & __YALIBC_LMAG) == __YALIBC_LINF) {
        c.u[0] = __YALIBC_LINF;
        c.u[1] &= ~__YALIBC_LMAG;
    }
    return c.z;
}
#else
#include "__ldbl_is_dbl.h"

long double complex cprojl(long double complex z)
{
    return cproj((double complex)z);
}
#endif
