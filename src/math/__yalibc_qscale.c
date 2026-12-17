/* __yalibc_qscale: the double d times 2^n, rounded once into binary128 by __yalibc_packl, ERANGE as it
   sets it, and answered as bits (__ldbl.h). When d is `inexact`, an approximation, a sticky bit below
   all of its own makes a subnormal or zero result ERANGE always; when not, ERANGE only if the scaling
   loses bits. A zero, an infinity or a NaN is d's exact conversion. */
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
__yalibc_u128 __yalibc_qscale(double d, long n, int inexact)
{
    union __yalibc_dbits v;
    __yalibc_u128 m;
    int e;

    v.d = d;
    if (!(v.u << 1) || __YALIBC_DFIELD(v.u) == 0x7FF)
        return __yalibc_dtoq(v.u);
    m = __yalibc_unpack(v.u, &e);
    /* Shifted 64 places, the sticky bit lies below any binary128's last bit. */
    if (inexact) {
        m = m << 64 | 1;
        e -= 64;
    }
    /* Past ±40000 every result is an infinity or a zero, as it is at ±40000. */
    if (n > 40000)
        n = 40000;
    if (n < -40000)
        n = -40000;
    return __yalibc_packl(m, e + (int)n, (int)(v.u >> 63));
}
#endif
