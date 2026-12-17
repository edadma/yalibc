/* __yalibc_islessgreater: islessgreater(x, y), x < y or x > y, false for NaNs (C99 §7.12.14.5). A function,
   so each argument is evaluated once; every real floating type converts to long double exactly. Where
   long double is binary128 (__ldbl.h) the two are compared as their bits: neither a NaN, and not equal
   — the same bits, or two zeros. */
#include <math.h>
#include "__ldbl.h"

int __yalibc_islessgreater(long double x, long double y)
{
#if __YALIBC_LDBL_BINARY128
    union __yalibc_ldbits a, b;
    __yalibc_u128 magnitude = ((__yalibc_u128)1 << __YALIBC_LSIGN) - 1;

    a.q = x;
    b.q = y;
    if ((a.u & magnitude) > __YALIBC_LINF || (b.u & magnitude) > __YALIBC_LINF)
        return 0;
    return a.u != b.u && ((a.u | b.u) & magnitude);
#else
    return x < y || x > y;
#endif
}
