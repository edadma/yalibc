/* llrintl: x rounded to the nearest long long, ties to even (C99 §7.12.9.5). Where long double is
   binary128 (__ldbl.h) by __yalibc_integrall and __yalibc_lintl: outside the range the bound
   saturated, with ERANGE, a NaN 0 with EDOM; elsewhere long double has double's format and this is
   llrint. */
#include <math.h>
#include <limits.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long long llrintl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    return __yalibc_lintl(__yalibc_integrall(v.u, 4), (int)sizeof(long long) * CHAR_BIT);
}
#else
#include "__ldbl_is_dbl.h"

long long llrintl(long double x)
{
    return llrint((double)x);
}
#endif
