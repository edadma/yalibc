/* __yalibc_qdouble: a binary128 long double's bits q rounded once to double, as __yalibc_qtod rounds
   them, errno left as it was: past double's range an infinity or a zero (__ldbl.h). */
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128 && __YALIBC_LDBL_MATH_DOUBLE
double __yalibc_qdouble(__yalibc_u128 q)
{
    union __yalibc_dbits d;
    int saved = errno;

    d.u = __yalibc_qtod(q);
    errno = saved;
    return d.d;
}
#endif
