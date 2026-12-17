/* __yalibc_qsplit: a finite nonzero binary128 long double's bits q as d · 2^*e, d a double of q's sign
   in [1, 2] in magnitude, q's 113-bit significand rounded once to 53 bits, ties to even (2 when the
   rounding carries out), with no range error whatever q's exponent (__ldbl.h). */
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
double __yalibc_qsplit(__yalibc_u128 q, int *e)
{
    union __yalibc_dbits d;
    __yalibc_u128 m, rest, half = (__yalibc_u128)1 << (__YALIBC_LFRAC - 53);
    int k;

    m = __yalibc_unpackl(q, &k);
    *e = k + __YALIBC_LFRAC;
    rest = m & (half + half - 1);
    m >>= __YALIBC_LFRAC - 52;
    if (rest > half || (rest == half && (m & 1)))
        m++;
    d.u = m >> 53 ? 0x4000000000000000ull : 0x3FF0000000000000ull | ((unsigned long long)m & __YALIBC_DFRAC);
    d.u |= (unsigned long long)(q >> __YALIBC_LSIGN) << 63;
    return d.d;
}
#endif
