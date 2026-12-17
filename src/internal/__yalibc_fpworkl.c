/* __yalibc_fpworkl: the work area of the long double's decimal conversions where it is binary128 —
   __yalibc_format_floatl's digits, __yalibc_strtodl's big integers — in the program's .bss only when
   one of them is linked (__ldbl.h). */
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
unsigned char __yalibc_fpworkl[__YALIBC_FPWORKL];
#endif
