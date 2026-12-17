/* ceill: the least integral value not below x (C99 §7.12.9.1). Where long double is binary128
   (__ldbl.h) by __yalibc_integrall; elsewhere long double has double's format and this is ceil. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double ceill(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    v.u = __yalibc_integrall(v.u, 2);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double ceill(long double x)
{
    return ceil((double)x);
}
#endif
