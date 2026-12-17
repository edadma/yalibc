/* __yalibc_signbitl: signbit of a long double wider than double, 1 when its sign bit is set, NaNs and
   zeros included (C99 §7.12.3.6), where long double is binary128 (__ldbl.h). */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
int __yalibc_signbitl(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    return (int)(v.u >> __YALIBC_LSIGN);
}
#endif
