/* __yalibc_integrall: a binary128 long double's bits rounded to an integral value by mode, as
   __yalibc_integral rounds a double: 0 toward zero (truncl), 1 down (floorl), 2 up (ceill), 3 to
   nearest with halfway cases away from zero (roundl), 4 to nearest with halfway cases to even
   (rintl). Done on the bits, so exact; the result keeps x's sign, a zero's too, and an integral value,
   an infinity or a NaN is x itself (__ldbl.h). */
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
__yalibc_u128 __yalibc_integrall(__yalibc_u128 x, int mode)
{
    __yalibc_u128 one, mask, rest, half, frac = x & __YALIBC_LFRACMASK;
    int field = __YALIBC_LFIELD(x), neg = (int)(x >> __YALIBC_LSIGN), up;

    if (field >= __YALIBC_LBIAS + __YALIBC_LFRAC)
        return x;
    if (field < __YALIBC_LBIAS) {
        /* |x| < 1: the result is 0 or 1, with x's sign. */
        if (!field && !frac)
            return x;
        up = mode == 1 ? neg : mode == 2 ? !neg : mode == 3 ? field == __YALIBC_LBIAS - 1
             : mode == 4 ? field == __YALIBC_LBIAS - 1 && frac : 0;
        return (x & ~__YALIBC_LMAG) | (up ? (__yalibc_u128)__YALIBC_LBIAS << __YALIBC_LFRAC : 0);
    }
    /* The bits below the units place go; rounding up adds a unit, a carry moving into the exponent. */
    one = (__yalibc_u128)1 << (__YALIBC_LBIAS + __YALIBC_LFRAC - field);
    mask = one - 1;
    rest = x & mask;
    if (!rest)
        return x;
    half = one >> 1;
    x &= ~mask;
    up = mode == 1 ? neg : mode == 2 ? !neg : mode == 3 ? rest >= half
         : mode == 4 ? rest > half || (rest == half && (x & one)) : 0;
    if (up)
        x += one;
    return x;
}
#endif
