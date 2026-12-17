/* __yalibc_tinyl: a binary128 long double's bits x itself, with ERANGE when x is subnormal: the result
   of a function f(x) = x + O(x^2) for a tiny x, which is never exact (__ldbl.h); __yalibc_tiny's twin. */
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
__yalibc_u128 __yalibc_tinyl(__yalibc_u128 x)
{
    if (!__YALIBC_LFIELD(x) && (x & __YALIBC_LFRACMASK))
        errno = ERANGE;
    return x;
}
#endif
