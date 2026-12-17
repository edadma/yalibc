/* __yalibc_qtod: the binary64 nearest a binary128 long double, read and answered as bits (__ldbl.h):
   the 113-bit significand's top 64 bits, the rest jammed into the last, rounded once by
   __yalibc_pack, ties to even, with ERANGE as it sets it. A NaN stays a quiet NaN of its sign with the
   top of its payload. No long double is converted, so no soft-float routine is called. */
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
unsigned long long __yalibc_qtod(__yalibc_u128 q)
{
    int neg = (int)(q >> __YALIBC_LSIGN), e;
    int field = __YALIBC_LFIELD(q);
    __yalibc_u128 m = q & __YALIBC_LFRACMASK;
    unsigned long long sign = neg ? __YALIBC_DSIGN : 0;

    if (field == __YALIBC_LEXPMAX)
        return sign | (m ? __YALIBC_DNAN | (unsigned long long)(m >> (__YALIBC_LFRAC - 52)) : __YALIBC_DEXP);
    if (!field && !m)
        return sign;
    m = __yalibc_unpackl(q, &e);
    return __yalibc_pack((unsigned long long)(m >> (__YALIBC_LFRAC - 63)) | ((m & (((__yalibc_u128)1 << (__YALIBC_LFRAC - 63)) - 1)) != 0),
                         e + __YALIBC_LFRAC - 63, neg, 0);
}
#endif
