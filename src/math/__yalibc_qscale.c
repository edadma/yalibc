/* __yalibc_qscale: the double d times 2^n, rounded once into binary128 by __yalibc_packl, ERANGE as it
   sets it, and answered as bits (__ldbl.h). A zero, an infinity or a NaN is d's exact conversion. */
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
__yalibc_u128 __yalibc_qscale(double d, long n)
{
    union __yalibc_dbits v;
    unsigned long long m;
    int e;

    v.d = d;
    if (!(v.u << 1) || __YALIBC_DFIELD(v.u) == 0x7FF)
        return __yalibc_dtoq(v.u);
    m = __yalibc_unpack(v.u, &e);
    /* Past ±40000 every result is an infinity or a zero, as it is at ±40000. */
    if (n > 40000)
        n = 40000;
    if (n < -40000)
        n = -40000;
    return __yalibc_packl(m, e + (int)n, (int)(v.u >> 63));
}
#endif
