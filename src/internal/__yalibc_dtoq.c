/* __yalibc_dtoq: the binary128 long double a binary64 is, exactly, read and answered as bits
   (__ldbl.h): every double, a subnormal among them, is a normal long double. A NaN stays a quiet NaN of
   its sign with its payload at the top of the long double's. */
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
__yalibc_u128 __yalibc_dtoq(unsigned long long d)
{
    __yalibc_u128 sign = (__yalibc_u128)(d >> 63) << __YALIBC_LSIGN;
    unsigned long long m;
    int e;

    if (__YALIBC_DFIELD(d) == 0x7FF) {
        m = d & __YALIBC_DFRAC;
        return sign | __YALIBC_LINF
               | (m ? (__yalibc_u128)(m | 0x0008000000000000ull) << (__YALIBC_LFRAC - 52) : 0);
    }
    if (!(d << 1))
        return sign;
    /* m · 2^e, m's bit 52 set, is 1.f · 2^(e + 52): the exponent field e + 52 + LBIAS, and the fraction
       m's bits below bit 52 at the top of the long double's. */
    m = __yalibc_unpack(d, &e);
    return sign | (__yalibc_u128)(e + 52 + __YALIBC_LBIAS) << __YALIBC_LFRAC
           | (((__yalibc_u128)m << (__YALIBC_LFRAC - 52)) & __YALIBC_LFRACMASK);
}
#endif
