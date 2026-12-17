/* lrint: x rounded to the nearest long, ties to even (C99 §7.12.9.5). Outside long's range the result
   is the conversion's, saturated, with ERANGE; a NaN gives 0 and EDOM. */
#include <math.h>
#include <errno.h>
#include <limits.h>

long lrint(double x)
{
    double r = rint(x);

    if (r != r)
        errno = EDOM;
    else if (r < (double)LONG_MIN || r >= -(double)LONG_MIN)
        errno = ERANGE;
    return (long)r;
}
