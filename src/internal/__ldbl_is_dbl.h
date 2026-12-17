/* Included by each member of the core that is a long double function computed by its double one —
   math.h's and complex.h's l functions, nexttoward, nexttowardf, strtold and wcstold — in the arm
   built where long double has double's format, and by nothing else. Such an arm is right only there, so
   compiling it for a target where long double is wider is an error here, at the member a port then
   supplies in its own version; a port's member of the same name takes the core's place and never meets
   this. Where the configuration header defines __YALIBC_LDBL_BINARY128 the binary128's own arms are
   built instead: strtold's, wcstold's, nexttoward's, nexttowardf's and those of the l functions whose
   results are exact, and with __YALIBC_LDBL_MATH_DOUBLE too those of the l functions computed through
   double's. The significand and both exponent limits are compared, not the sizes: a long double may be
   padded. */
#ifndef __YALIBC_LDBL_IS_DBL_H
#define __YALIBC_LDBL_IS_DBL_H

#include <float.h>

_Static_assert(LDBL_MANT_DIG == DBL_MANT_DIG && LDBL_MAX_EXP == DBL_MAX_EXP && LDBL_MIN_EXP == DBL_MIN_EXP,
               "this port's long double is wider than double: supply this member; where it is binary128, __YALIBC_LDBL_BINARY128 in the configuration header answers the exact members, and __YALIBC_LDBL_MATH_DOUBLE with it the transcendental ones, through double");

#endif
