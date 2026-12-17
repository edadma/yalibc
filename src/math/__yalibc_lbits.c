/* __yalibc_lbits: a binary128 long double's bits (__ldbl.h), read in a member of their own: a compiler
   that saw a member's tests of the bits as tests of the value would turn some of them into comparisons
   of long doubles, calls of the soft-float routines. */
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
__yalibc_u128 __yalibc_lbits(long double x)
{
    union __yalibc_ldbits v;

    v.q = x;
    return v.u;
}
#endif
