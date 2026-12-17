/* strtold: the long double that s spells (C99 §7.20.1.3). Where the configuration header defines
   __YALIBC_LDBL_BINARY128 it is read by __yalibc_strtodl as strtod reads a double: rounded once to the
   binary128, ties to even; ±HUGE_VALL and ERANGE past the largest; ERANGE for a subnormal or zero
   result that is not exact. Elsewhere long double has double's format, so this is strtod. */
#include <stdlib.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double strtold(const char *restrict s, char **restrict end)
{
    union __yalibc_ldbits v;

    v.u = __yalibc_strtodl(s, end, 0, 0);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double strtold(const char *restrict s, char **restrict end)
{
    return strtod(s, end);
}
#endif
