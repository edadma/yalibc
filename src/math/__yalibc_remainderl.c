/* __yalibc_remainderl: x - n·y for binary128 long doubles' bits, exact, n the quotient x/y truncated
   (fmodl) or, when nearest, rounded to nearest with ties to even (remainderl, remquol), as
   __yalibc_remainder computes it for doubles (__ldbl.h). *quo is the low 15 bits of |n| with the sign
   of x/y. A NaN operand gives a NaN; an infinite x or a zero y a NaN and EDOM; an infinite y, or a zero
   x, gives x. The quotient is found bit by bit over the exponents' difference, on the 113-bit
   significands, so nothing is rounded. */
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
__yalibc_u128 __yalibc_remainderl(__yalibc_u128 x, __yalibc_u128 y, int nearest, int *quo)
{
    __yalibc_u128 mx, my, r;
    unsigned q = 0;
    int ex, ey, neg, flip = 0;

    *quo = 0;
    if (__YALIBC_LISNAN(x) || __YALIBC_LISNAN(y))
        return (__YALIBC_LISNAN(x) ? x : y) | __YALIBC_LQUIET;
    if (__YALIBC_LFIELD(x) == __YALIBC_LEXPMAX || !(y & __YALIBC_LMAG)) {
        errno = EDOM;
        return __YALIBC_LNAN;
    }
    if (__YALIBC_LFIELD(y) == __YALIBC_LEXPMAX || !(x & __YALIBC_LMAG))
        return x;
    neg = (int)(x >> __YALIBC_LSIGN);
    mx = __yalibc_unpackl(x, &ex);
    my = __yalibc_unpackl(y, &ey);
    if (ex < ey) {
        /* |x| < |y|: n is 0, or 1 when x is nearer y than 0, which takes ex one below ey. */
        if (!nearest || ex != ey - 1 || mx <= my)
            return x;
        r = my + my - mx;
        ey = ex;
        q = 1;
        flip = 1;
    } else {
        r = mx;
        for (ex -= ey; ex > 0; ex--) {
            if (r >= my) {
                r -= my;
                q++;
            }
            r += r;
            q += q;
        }
        if (r >= my) {
            r -= my;
            q++;
        }
        if (nearest && (r + r > my || (r + r == my && (q & 1)))) {
            r = my - r;
            q++;
            flip = 1;
        }
    }
    *quo = (int)(q & 0x7FFF);
    if ((x ^ y) >> __YALIBC_LSIGN)
        *quo = -*quo;
    if (!r)
        return x & ~__YALIBC_LMAG;
    return __yalibc_packl(r, ey, neg ^ flip);
}
#endif
