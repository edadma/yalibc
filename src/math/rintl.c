/* rintl: x rounded to an integral value in the rounding mode, which is always to nearest with ties to
   even (C99 §7.12.9.4). Where long double is binary128 (__ldbl.h) by __yalibc_integrall; elsewhere
   long double has double's format and this is rint. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double rintl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    v.u = __yalibc_integrall(v.u, 4);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double rintl(long double x)
{
    return rint((double)x);
}
#endif
