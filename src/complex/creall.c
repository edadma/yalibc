/* creall (C11 §7.3.9.6): the real part. Where long double is binary128 (__complex.h) the first part's
   bits; elsewhere long double is binary64 and this is creal. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128
long double creall(long double complex z)
{
    union __yalibc_lcbits c;
    union __yalibc_ldbits v;

    c.z = z;
    v.u = c.u[0];
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double creall(long double complex z)
{
    return creal((double complex)z);
}
#endif
