/* __yalibc_qlog: log(q · 2^k) for the bits q of a positive finite long double, as a double, for the
   long double functions computed through double's where q lies past double's range (__ldbl.h): q is
   d · 2^e by __yalibc_qsplit and the result (e + k) log 2 + log d, log 2 split so that (e + k) times
   its top part is exact. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
#define LN2_HI 0x1.62e42feep-1
#define LN2_LO 0x1.a39ef35793c76p-33

double __yalibc_qlog(__yalibc_u128 q, int k)
{
    int e;
    double d = __yalibc_qsplit(q, &e);

    e += k;
    return e * LN2_HI + (log(d) + e * LN2_LO);
}
#endif
