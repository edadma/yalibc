/* ldexpl: x times 2 to the n; FLT_RADIX is 2. Where long double is binary128 (__ldbl.h) this is
   scalbnl; elsewhere long double has double's format and it is scalbn. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double ldexpl(long double x, int n)
{
    return scalbnl(x, n);
}
#else
#include "__ldbl_is_dbl.h"

long double ldexpl(long double x, int n)
{
    return scalbn((double)x, n);
}
#endif
