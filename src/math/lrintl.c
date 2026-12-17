/* lrintl: x rounded to the nearest long, ties to even (C99 §7.12.9.5). Where long double is binary128
   (__ldbl.h) by __yalibc_integrall and __yalibc_lintl: outside long's range the bound saturated, with
   ERANGE, a NaN 0 with EDOM; elsewhere long double has double's format and this is lrint. */
#include <math.h>
#include <limits.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long lrintl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    return (long)__yalibc_lintl(__yalibc_integrall(v.u, 4), (int)sizeof(long) * CHAR_BIT);
}
#else
#include "__ldbl_is_dbl.h"

long lrintl(long double x)
{
    return lrint((double)x);
}
#endif
