/* roundl: x rounded to the nearest integral value, halfway cases away from zero (C99 §7.12.9.6). Where
   long double is binary128 (__ldbl.h) by __yalibc_integrall; elsewhere long double has double's format
   and this is round. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double roundl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    v.u = __yalibc_integrall(v.u, 3);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double roundl(long double x)
{
    return round((double)x);
}
#endif
