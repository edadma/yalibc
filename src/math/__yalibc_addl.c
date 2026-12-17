/* __yalibc_addl: x + y for binary128 long doubles' bits, rounded once (__ldbl.h). Each significand is
   placed with its top bit at bit 125 and the one with the smaller exponent shifted right, every bit it
   loses jammed into its last; the sum or difference is then exact but for that bit, which lies far
   below the rounding place, and __yalibc_packl rounds it once, ERANGE as it sets it. A NaN operand
   gives the first NaN, quiet; infinities of opposite signs a NaN and EDOM; an exact zero sum of
   nonzero operands is +0, and of two zeros -0 only when both are. */
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
__yalibc_u128 __yalibc_addl(__yalibc_u128 x, __yalibc_u128 y)
{
    __yalibc_u128 mx, my, t, lost;
    int ex, ey, k, neg;

    if (__YALIBC_LISNAN(x) || __YALIBC_LISNAN(y))
        return (__YALIBC_LISNAN(x) ? x : y) | __YALIBC_LQUIET;
    if (__YALIBC_LFIELD(x) == __YALIBC_LEXPMAX) {
        if (__YALIBC_LFIELD(y) == __YALIBC_LEXPMAX && (x ^ y) >> __YALIBC_LSIGN) {
            errno = EDOM;
            return __YALIBC_LNAN;
        }
        return x;
    }
    if (__YALIBC_LFIELD(y) == __YALIBC_LEXPMAX)
        return y;
    if (!(x & __YALIBC_LMAG))
        return y & __YALIBC_LMAG ? y : x & y;
    if (!(y & __YALIBC_LMAG))
        return x;
    mx = __yalibc_unpackl(x, &ex) << (125 - __YALIBC_LFRAC);
    my = __yalibc_unpackl(y, &ey) << (125 - __YALIBC_LFRAC);
    neg = (int)(x >> __YALIBC_LSIGN);
    /* x the larger in magnitude. */
    if (ey > ex || (ey == ex && my > mx)) {
        t = mx;
        mx = my;
        my = t;
        k = ex;
        ex = ey;
        ey = k;
        neg = (int)(y >> __YALIBC_LSIGN);
    }
    k = ex - ey;
    if (k > 127)
        my = 1;
    else if (k) {
        lost = my & (((__yalibc_u128)1 << k) - 1);
        my = (my >> k) | (lost != 0);
    }
    if (!((x ^ y) >> __YALIBC_LSIGN))
        return __yalibc_packl(mx + my, ex - (125 - __YALIBC_LFRAC), neg);
    if (mx == my)
        return 0;
    return __yalibc_packl(mx - my, ex - (125 - __YALIBC_LFRAC), neg);
}
#endif
