/* copysignl: |x| with y's sign bit, NaNs included (C99 §7.12.11.1, F.9.8.1). Where long double is
   binary128 (__ldbl.h) done on the bits; elsewhere long double has double's format and this is
   copysign. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double copysignl(long double x, long double y)
{
    union __yalibc_ldbits v, s;

    v.q = x;
    s.q = y;
    v.u = (v.u & __YALIBC_LMAG) | (s.u & ~__YALIBC_LMAG);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double copysignl(long double x, long double y)
{
    return copysign((double)x, (double)y);
}
#endif
