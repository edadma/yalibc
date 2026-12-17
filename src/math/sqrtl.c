/* sqrtl: the square root, correctly rounded (C99 §7.12.7.5, F.9.4.5). Where long double is binary128
   (__ldbl.h) it is done on the bits as sqrt does it for doubles: x = m · 2^e with e made even, the
   integer square root of m · 2^118, 116 bits, found two bits of the radicand at a time with its
   remainder, whose being nonzero is jammed below the root's last bit, and __yalibc_packl rounds once.
   A NaN, a zero and +∞ are x itself; a negative x but -0 is a NaN and EDOM. Elsewhere long double has
   double's format and this is sqrt. */
#include <math.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double sqrtl(long double x)
{
    union __yalibc_ldbits v;
    __yalibc_u128 m, root = 0, rem = 0, trial;
    int e, i;

    v.u = __yalibc_lbits(x);
    if (__YALIBC_LISNAN(v.u) || !(v.u & __YALIBC_LMAG) || v.u == __YALIBC_LINF)
        return x;
    if (v.u >> __YALIBC_LSIGN) {
        errno = EDOM;
        v.u = __YALIBC_LNAN;
        return v.q;
    }
    m = __yalibc_unpackl(v.u, &e);
    if (e & 1) {
        m += m;
        e--;
    }
    /* m below 2^114, 57 pairs of bits, then 59 pairs of zeros. */
    for (i = 56; i >= -59; i--) {
        rem = rem << 2 | (i >= 0 ? (m >> (2 * i)) & 3 : 0);
        trial = root << 2 | 1;
        root += root;
        if (rem >= trial) {
            rem -= trial;
            root++;
        }
    }
    v.u = __yalibc_packl(root | (rem != 0), (e - 118) / 2, 0);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double sqrtl(long double x)
{
    return sqrt((double)x);
}
#endif
