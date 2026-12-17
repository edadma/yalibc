/* __yalibc_packl: an exact binary value rounded once into the long double, where it is binary128
   (__ldbl.h); __yalibc_pack's twin over a 128-bit q. strtold, scanf's L conversions and wcstold end
   here, so each rounds once, to nearest with ties to even, the subnormals included. */
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
__yalibc_u128 __yalibc_packl(__yalibc_u128 q, int e, int neg)
{
    __yalibc_u128 sign = (__yalibc_u128)(neg != 0) << __YALIBC_LSIGN;
    __yalibc_u128 m, rest, half, bits;
    int drop;

    if (!q)
        return sign;
    /* q · 2^e with q's top bit set: the significand keeps LFRAC + 1 bits and drops the rest, more where
       the value is below the normal range. */
    while (!(q >> 120)) {
        q <<= 8;
        e -= 8;
    }
    while (!(q >> 127)) {
        q += q;
        e--;
    }
    drop = 127 - __YALIBC_LFRAC;
    if (e + drop < -__YALIBC_LLOW)
        drop = -__YALIBC_LLOW - e;
    if (drop > 128) {
        m = 0;
        rest = 1;
    } else if (drop == 128) {
        /* Half the least subnormal or more: a tie rounds to the even 0. */
        m = q > ((__yalibc_u128)1 << 127);
        rest = 1;
    } else {
        half = (__yalibc_u128)1 << (drop - 1);
        rest = q & (half + half - 1);
        m = q >> drop;
        if (rest > half || (rest == half && (m & 1)))
            m++;
    }
    e += drop;
    if (e > __YALIBC_LHIGH) {
        errno = ERANGE;
        return sign | __YALIBC_LINF;
    }
    /* m · 2^e: a normal value's m carries the hidden bit into the exponent field, a subnormal's
       (e the least) has none, and a carry out of the significand moves the exponent up by one. */
    bits = ((__yalibc_u128)(e + __YALIBC_LLOW) << __YALIBC_LFRAC) + m;
    if (bits >= __YALIBC_LINF) {
        errno = ERANGE;
        return sign | __YALIBC_LINF;
    }
    if (rest && bits < __YALIBC_LHIDDEN)
        errno = ERANGE;
    return sign | bits;
}
#endif
