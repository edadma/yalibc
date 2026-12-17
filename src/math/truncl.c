/* truncl: x rounded toward zero to an integral value (C99 §7.12.9.8). Where long double is binary128
   (__ldbl.h) by __yalibc_integrall; elsewhere long double has double's format and this is trunc. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double truncl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    v.u = __yalibc_integrall(v.u, 0);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double truncl(long double x)
{
    return trunc((double)x);
}
#endif
