/* cimagl (C11 §7.3.9.2): the imaginary part. Where long double is binary128 (__complex.h) the second
   part's bits; elsewhere long double is binary64 and this is cimag. */
#include <complex.h>
#include "__complex.h"

#if __YALIBC_LDBL_BINARY128
long double cimagl(long double complex z)
{
    union __yalibc_lcbits c;
    union __yalibc_ldbits v;

    c.z = z;
    v.u = c.u[1];
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double cimagl(long double complex z)
{
    return cimag((double complex)z);
}
#endif
