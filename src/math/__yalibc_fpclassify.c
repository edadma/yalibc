/* __yalibc_fpclassify: fpclassify of a double (C99 §7.12.3.1), and of a long double where it has
   double's format, read from the bits. */
#include <float.h>
#include <math.h>
#include "__fp.h"

/* math.h's fpclassify passes a long double here as a double, which keeps its class only where long
   double has double's format; with __YALIBC_LDBL_BINARY128 it passes one to __yalibc_fpclassifyl. */
#if !__YALIBC_LDBL_BINARY128
_Static_assert(LDBL_MANT_DIG == DBL_MANT_DIG && LDBL_MAX_EXP == DBL_MAX_EXP && LDBL_MIN_EXP == DBL_MIN_EXP,
               "this port's long double is wider than double: where it is binary128, define __YALIBC_LDBL_BINARY128 in the configuration header; the core classifies no other wider long double");
#endif

int __yalibc_fpclassify(double x)
{
    union __yalibc_dbits v;
    int field;

    v.d = x;
    field = __YALIBC_DFIELD(v.u);
    if (field == 0x7FF)
        return v.u & __YALIBC_DFRAC ? FP_NAN : FP_INFINITE;
    if (!field)
        return v.u << 1 ? FP_SUBNORMAL : FP_ZERO;
    return FP_NORMAL;
}
