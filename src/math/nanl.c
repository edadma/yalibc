/* nanl: a quiet NaN, the canonical one whatever tag says (C99 §7.12.11.2). Where long double is
   binary128 (__ldbl.h) its bits, the quiet bit alone; elsewhere long double has double's format and
   this is nan. */
#include <math.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
long double nanl(const char *tag)
{
    union __yalibc_ldbits v;

    (void)tag;
    v.u = __YALIBC_LNAN;
    return v.q;
}
#else
#include "__ldbl_is_dbl.h"

long double nanl(const char *tag)
{
    return nan(tag);
}
#endif
