/* lrintf: the float x rounded to the nearest long, ties to even (C99 §7.12.9.5), on its own bits by
   __yalibc_integralf. Outside long's range the result is the conversion's, saturated, with ERANGE; a
   NaN gives 0 and EDOM. */
#include <math.h>
#include <errno.h>
#include <limits.h>
#include "__math.h"

long lrintf(float x)
{
    float r = __yalibc_integralf(x, 4);

    if (r != r)
        errno = EDOM;
    else if (r < (float)LONG_MIN || r >= -(float)LONG_MIN)
        errno = ERANGE;
    return (long)r;
}
