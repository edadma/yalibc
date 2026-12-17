/* lroundl: x rounded to the nearest long, halfway cases away from zero (C99 §7.12.9.7). Where long
   double is binary128 (__ldbl.h) by __yalibc_integrall and __yalibc_lintl: outside long's range the
   bound saturated, with ERANGE, a NaN 0 with EDOM; elsewhere long double has double's format and this
   is lround. */
#include <math.h>
#include <limits.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long lroundl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    return (long)__yalibc_lintl(__yalibc_integrall(v.u, 3), (int)sizeof(long) * CHAR_BIT);
}
#else
#include "__ldbl_is_dbl.h"

long lroundl(long double x)
{
    return lround((double)x);
}
#endif
