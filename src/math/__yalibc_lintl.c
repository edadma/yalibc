/* __yalibc_lintl: a binary128 long double's integral value (bits, as __yalibc_integrall answers them)
   as a two's complement integer of `bits` bits, 64 at most (__ldbl.h): outside that range the bound it
   lies past, an infinity's too, with ERANGE, and a NaN 0 with EDOM, as lround and its fellows answer
   (lroundl, llroundl, lrintl, llrintl). */
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long long __yalibc_lintl(__yalibc_u128 r, int bits)
{
    unsigned long long limit = 1ull << (bits - 1), m;
    int field = __YALIBC_LFIELD(r), neg = (int)(r >> __YALIBC_LSIGN);

    if (__YALIBC_LISNAN(r)) {
        errno = EDOM;
        return 0;
    }
    if (field < __YALIBC_LBIAS)
        return 0;
    if (field >= __YALIBC_LBIAS + bits - 1) {
        /* At least 2^(bits - 1) in magnitude: in range only as -2^(bits - 1) itself. */
        if (!neg || field != __YALIBC_LBIAS + bits - 1 || (r & __YALIBC_LFRACMASK))
            errno = ERANGE;
        return neg ? -(long long)(limit - 1) - 1 : (long long)(limit - 1);
    }
    m = (unsigned long long)(((r & __YALIBC_LFRACMASK) | __YALIBC_LHIDDEN) >> (__YALIBC_LBIAS + __YALIBC_LFRAC - field));
    return neg ? -(long long)m : (long long)m;
}
#endif
