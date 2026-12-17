/* __yalibc_qcall: a long double function of one argument computed through its double one, where long
   double is binary128 and the configuration header defines __YALIBC_LDBL_MATH_DOUBLE (__ldbl.h): x
   rounded once to double, errno restored after the conversion so that only f sets it, f called, and
   its result converted exactly. */
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
__yalibc_u128 __yalibc_qcall(__yalibc_u128 x, double (*f)(double))
{
    union __yalibc_dbits d;
    int saved = errno;

    d.u = __yalibc_qtod(x);
    errno = saved;
    d.d = f(d.d);
    return __yalibc_dtoq(d.u);
}
#endif
