/* llroundl: x rounded to the nearest long long, halfway cases away from zero (C99 §7.12.9.7). Where
   long double is binary128 (__ldbl.h) by __yalibc_integrall and __yalibc_lintl: outside the range the
   bound saturated, with ERANGE, a NaN 0 with EDOM; elsewhere long double has double's format and this
   is llround. */
#include <math.h>
#include <limits.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long long llroundl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    return __yalibc_lintl(__yalibc_integrall(v.u, 3), (int)sizeof(long long) * CHAR_BIT);
}
#else
#include "__ldbl_is_dbl.h"

long long llroundl(long double x)
{
    return llround((double)x);
}
#endif
