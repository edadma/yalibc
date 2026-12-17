/* erfcl: the complementary error function (C99 §7.12.8.2). Where long double is binary128 and the
   configuration header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h), erfc of x rounded to double; from
   x = 26, where double's result runs into its subnormals and binary128's does not, the asymptotic
   series e^-x² / (x √π) · (1 - 1/(2x²) + 3/(2x²)² - …) to its seventh term (the eighth is below 2^-62),
   x² a pair by fma and e^-x² by __yalibc_qexp, scaled once into binary128, which underflows (ERANGE)
   past 106.5 as binary128's does; past 120 the result is +0 with ERANGE. Elsewhere long double has
   double's format and this is erfc. */
#include <math.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
#define INV_SQRTPI 0x1.20dd750429b6dp-1

long double erfcl(long double x)
{
    union __yalibc_ldbits v;
    double d, p, z, s;
    int n;

    v.q = x;
    d = __yalibc_qdouble(v.u);
    if (d >= 26 && __YALIBC_LFIELD(v.u) < __YALIBC_LEXPMAX) {
        if (d > 120) {
            errno = ERANGE;
            v.u = 0;
            return v.q;
        }
        p = d * d;
        z = 0.5 / p;
        s = 1 - z * (1 - 3 * z * (1 - 5 * z * (1 - 7 * z * (1 - 9 * z * (1 - 11 * z * (1 - 13 * z))))));
        p = __yalibc_qexp(-p, -fma(d, d, -p), &n);
        v.u = __yalibc_qscale(p * s * INV_SQRTPI / d, n, 1);
    } else
        v.u = __yalibc_qcall(v.u, erfc);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double erfcl(long double x)
{
    return erfc((double)x);
}
#endif
