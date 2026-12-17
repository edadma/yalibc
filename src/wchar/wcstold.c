/* wcstold: the long double that the wide string s spells (C99 §7.24.4.1.1). Where the configuration
   header defines __YALIBC_LDBL_BINARY128 it is read by __yalibc_strtodl as wcstod reads a double:
   rounded once to the binary128, ties to even; ±HUGE_VALL and ERANGE past the largest; ERANGE for a
   subnormal or zero result that is not exact. Elsewhere long double has double's format, so this is
   wcstod. */
#include <wchar.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double wcstold(const wchar_t *restrict s, wchar_t **restrict end)
{
    union __yalibc_ldbits v;

    v.u = __yalibc_strtodl((const char *)s, (char **)end, 0, 1);
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double wcstold(const wchar_t *restrict s, wchar_t **restrict end)
{
    return wcstod(s, end);
}
#endif
