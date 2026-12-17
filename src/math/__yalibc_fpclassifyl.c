/* __yalibc_fpclassifyl: fpclassify of a long double wider than double (C99 §7.12.3.1), read from its
   bits, where long double is binary128 (__ldbl.h); math.h's fpclassify calls it for an argument of
   long double's size. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
int __yalibc_fpclassifyl(long double x)
{
    union __yalibc_ldbits v;
    int field;

    v.q = x;
    field = __YALIBC_LFIELD(v.u);
    if (field == __YALIBC_LEXPMAX)
        return v.u & __YALIBC_LFRACMASK ? FP_NAN : FP_INFINITE;
    /* The fraction is tested, not the bits past the sign, which a compiler may read as a comparison of
       the long double with zero, a call of the soft-float routines. */
    if (!field)
        return v.u & __YALIBC_LFRACMASK ? FP_SUBNORMAL : FP_ZERO;
    return FP_NORMAL;
}
#endif
