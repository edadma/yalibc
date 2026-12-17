/* nexttowardl: the next long double after x toward y (C99 §7.12.11.4), which for long double is
   nextafterl. Where long double is binary128 (__ldbl.h) it calls nextafterl; elsewhere long double has
   double's format and it is nextafter. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double nexttowardl(long double x, long double y)
{
    return nextafterl(x, y);
}
#else
#include "__ldbl_is_dbl.h"

long double nexttowardl(long double x, long double y)
{
    return nextafter((double)x, (double)y);
}
#endif
