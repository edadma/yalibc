/* remainderl: x - n·y, n the nearest integer to x/y with ties to even, exact (C99 §7.12.10.2,
   F.9.7.2); an infinite x or a zero y is a NaN and EDOM. Where long double is binary128 (__ldbl.h) by
   __yalibc_remainderl; elsewhere long double has double's format and this is remainder. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double remainderl(long double x, long double y)
{
    union __yalibc_ldbits a, b;
    int quo;

    a.q = x;
    b.q = y;
    a.u = __yalibc_remainderl(a.u, b.u, 1, &quo);
    return a.q;
}
#else
#include "__ldbl_is_dbl.h"

long double remainderl(long double x, long double y)
{
    return remainder((double)x, (double)y);
}
#endif
