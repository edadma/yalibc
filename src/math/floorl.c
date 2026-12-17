/* floorl: the greatest integral value not above x (C99 §7.12.9.2). Where long double is binary128
   (__ldbl.h) by __yalibc_integrall; elsewhere long double has double's format and this is floor. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double floorl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    v.u = __yalibc_integrall(v.u, 1);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double floorl(long double x)
{
    return floor((double)x);
}
#endif
