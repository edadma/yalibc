/* nearbyintl: rintl without the inexact exception; there is no floating-point environment for rint to
   raise anything in. Where long double is binary128 (__ldbl.h) this is rintl; elsewhere long double
   has double's format and it is rint. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double nearbyintl(long double x)
{
    return rintl(x);
}
#else
#include "__ldbl_is_dbl.h"

long double nearbyintl(long double x)
{
    return rint((double)x);
}
#endif
