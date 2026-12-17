/* __yalibc_unpackl: the magnitude of a finite nonzero long double as m · 2^e, m with bit LFRAC set, a
   subnormal normalized; __yalibc_unpack's twin where long double is binary128 (__ldbl.h). */
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
__yalibc_u128 __yalibc_unpackl(__yalibc_u128 u, int *e)
{
    int field = __YALIBC_LFIELD(u);
    __yalibc_u128 m = u & __YALIBC_LFRACMASK;

    if (field) {
        *e = field - __YALIBC_LBIAS - __YALIBC_LFRAC;
        return m | __YALIBC_LHIDDEN;
    }
    *e = -__YALIBC_LLOW;
    while (!(m & __YALIBC_LHIDDEN)) {
        m += m;
        --*e;
    }
    return m;
}
#endif
