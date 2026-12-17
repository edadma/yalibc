/* scalbnl: x · 2^n (C99 §7.12.6.13). Where long double is binary128 (__ldbl.h) this is scalblnl;
   elsewhere long double has double's format and it is scalbn. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double scalbnl(long double x, int n)
{
    return scalblnl(x, n);
}
#else
#include "__ldbl_is_dbl.h"

long double scalbnl(long double x, int n)
{
    return scalbn((double)x, n);
}
#endif
