/* The configuration header presets/aarch64-none-elf names, as a port's for a target whose long double
   is binary128 would be: it turns on the core's binary128 long double and its transcendental l
   functions computed through double's (README.md § Porting). */
#define __YALIBC_LDBL_BINARY128 1
#define __YALIBC_LDBL_MATH_DOUBLE 1
