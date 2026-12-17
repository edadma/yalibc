/* remquol: remainderl(x, y), and in *quo the low 15 bits of the quotient's magnitude with its sign
   (C99 §7.12.10.3). Where long double is binary128 (__ldbl.h) by __yalibc_remainderl; elsewhere long
   double has double's format and this is remquo. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double remquol(long double x, long double y, int *quo)
{
    union __yalibc_ldbits a, b;

    a.q = x;
    b.q = y;
    a.u = __yalibc_remainderl(a.u, b.u, 1, quo);
    return a.q;
}
#else
#include "__ldbl_is_dbl.h"

long double remquol(long double x, long double y, int *quo)
{
    return remquo((double)x, (double)y, quo);
}
#endif
