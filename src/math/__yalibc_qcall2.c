/* __yalibc_qcall2: a long double function of two arguments computed through its double one, where long
   double is binary128 and the configuration header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h): each
   argument rounded once to double, errno restored after the conversions so that only f sets it, f
   called, and its result converted exactly. */
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
__yalibc_u128 __yalibc_qcall2(__yalibc_u128 x, __yalibc_u128 y, double (*f)(double, double))
{
    union __yalibc_dbits a, b;
    int saved = errno;

    a.u = __yalibc_qtod(x);
    b.u = __yalibc_qtod(y);
    errno = saved;
    a.d = f(a.d, b.d);
    return __yalibc_dtoq(a.u);
}
#endif
