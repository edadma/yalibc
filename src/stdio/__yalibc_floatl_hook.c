/* __yalibc_floatl_hook: the address of __yalibc_format_floatl, the formatter of the printf family's
   floating conversions of a binary128 long double (L), for __format to call through where the
   configuration header defines __YALIBC_LDBL_BINARY128; the portable definition, an ordinary
   reference, as __yalibc_float_hook.c is for the double formatter. A port whose linker has weak imports
   supplies its own member of this name holding a weak reference, which leaves the formatter and its
   work area out of a program that prints no long double (README.md § Porting). Where the switch is off
   it is nothing. */
#include "__stdio.h"

#if __YALIBC_LDBL_BINARY128
__yalibc_conv *const __yalibc_floatl_hook = __yalibc_format_floatl;
#endif
