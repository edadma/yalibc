/* conjl (C11 §7.3.9.4): the imaginary part's sign reversed, nothing else touched — a NaN's sign too.
   Where long double is binary128 (__complex.h) done on the bits; elsewhere long double is binary64 and
   this is conj. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128
long double complex conjl(long double complex z)
{
    union __yalibc_lcbits c;

    c.z = z;
    c.u[1] ^= ~__YALIBC_LMAG;
    return c.z;
}
#else
#include "__ldbl_is_dbl.h"

long double complex conjl(long double complex z)
{
    return conj((double complex)z);
}
#endif
