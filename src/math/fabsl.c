/* fabsl: |x| (C99 §7.12.7.2). Where long double is binary128 (__ldbl.h), x's bits with the sign
   cleared; elsewhere long double has double's format and this is fabs. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double fabsl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    v.u &= __YALIBC_LMAG;
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double fabsl(long double x)
{
    return fabs((double)x);
}
#endif
