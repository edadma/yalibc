/* The aarch64-Linux test port's configuration header, which yalibc's headers include as
   @CONFIG_HEADER@: the target's long double is IEEE binary128. */

/* long double is binary128, which the core converts and classifies as it does no wider format. */
#define __YALIBC_LDBL_BINARY128 1

/* math.h's long double functions are their double functions', each result rounded to double. */
#define __YALIBC_LDBL_MATH_DOUBLE 1
