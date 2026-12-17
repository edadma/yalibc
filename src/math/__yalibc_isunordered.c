/* __yalibc_isunordered: isunordered(x, y), whether either is a NaN (C99 §7.12.14.6). A function, so each
   argument is evaluated once. Where long double is binary128 (__ldbl.h) a NaN is told by its bits. */
#include <math.h>
#include "__ldbl.h"

int __yalibc_isunordered(long double x, long double y)
{
#if __YALIBC_LDBL_BINARY128
    union __yalibc_ldbits a, b;
    __yalibc_u128 magnitude = ((__yalibc_u128)1 << __YALIBC_LSIGN) - 1;

    a.q = x;
    b.q = y;
    return (a.u & magnitude) > __YALIBC_LINF || (b.u & magnitude) > __YALIBC_LINF;
#else
    return x != x || y != y;
#endif
}
