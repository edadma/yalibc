/* ilogbl: the unbiased exponent of x as an int, subnormals by their own (C99 §7.12.6.5); a zero gives
   FP_ILOGB0, an infinity INT_MAX and a NaN FP_ILOGBNAN, each with EDOM. Where long double is binary128
   (__ldbl.h) read from the bits; elsewhere long double has double's format and this is ilogb. */
#include <math.h>
#include <limits.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
int ilogbl(long double x)
{
    union __yalibc_ldbits v;
    int e;

    v.u = __yalibc_lbits(x);
    if (!(v.u & __YALIBC_LMAG)) {
        errno = EDOM;
        return FP_ILOGB0;
    }
    if (__YALIBC_LFIELD(v.u) == __YALIBC_LEXPMAX) {
        errno = EDOM;
        return __YALIBC_LISNAN(v.u) ? FP_ILOGBNAN : INT_MAX;
    }
    __yalibc_unpackl(v.u, &e);
    return e + __YALIBC_LFRAC;
}
#else
#include "__ldbl_is_dbl.h"

int ilogbl(long double x)
{
    return ilogb((double)x);
}
#endif
