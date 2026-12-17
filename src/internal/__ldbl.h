/* What the members share that handle a long double wider than double, built where the port's
   configuration header defines __YALIBC_LDBL_BINARY128 as 1 (README.md § Porting): long double is then
   IEEE binary128, which the compiler's own values must say, and each such member reads and writes a
   value as its bits in an unsigned __int128, never converting or computing with a long double, so no
   member calls the compiler's soft-float routines. Without the switch these are not defined and the
   members that use them compile to nothing. */
#ifndef __YALIBC_LDBL_INTERNAL_H
#define __YALIBC_LDBL_INTERNAL_H

#include <float.h>
#include <stddef.h>
#include "__fp.h"

#if __YALIBC_LDBL_BINARY128

_Static_assert(LDBL_MANT_DIG == 113 && LDBL_MAX_EXP == 16384 && LDBL_MIN_EXP == -16381,
               "__YALIBC_LDBL_BINARY128 is defined, but this compiler's long double is not IEEE binary128");
_Static_assert(DBL_MANT_DIG == 53 && sizeof(long double) == 16,
               "__YALIBC_LDBL_BINARY128 asks for a binary64 double and a 16-byte long double");

#ifdef __SIZEOF_INT128__
__extension__ typedef unsigned __int128 __yalibc_u128;
#define __YALIBC_HAS_INT128 1
#else
#define __YALIBC_HAS_INT128 0
#endif
_Static_assert(__YALIBC_HAS_INT128, "__YALIBC_LDBL_BINARY128 needs the compiler's unsigned __int128");

/* The format, as a table the members read: the fraction field's bits, 1 where the significand's
   leading bit is stored in the value (as the x87's is) and 0 where it is hidden, the exponent field's
   bits and its bias. The exponent field lies above the stored significand and the sign above it, the
   whole little-endian in 16 bytes. Derived: the significand's bits with its leading one, the sign's
   bit, the exponent field of the infinities and NaNs, and the exponents of the least subnormal's unit
   (negated) and the greatest finite value's unit. */
#define __YALIBC_LFRAC 112
#define __YALIBC_LEXPLICIT 0
#define __YALIBC_LEXPBITS 15
#define __YALIBC_LBIAS 16383
#define __YALIBC_LMANT (__YALIBC_LFRAC + 1)
#define __YALIBC_LSIGN (__YALIBC_LFRAC + __YALIBC_LEXPLICIT + __YALIBC_LEXPBITS)
#define __YALIBC_LEXPMAX ((1 << __YALIBC_LEXPBITS) - 1)
#define __YALIBC_LLOW (__YALIBC_LBIAS - 1 + __YALIBC_LFRAC)
#define __YALIBC_LHIGH (__YALIBC_LEXPMAX - 1 - __YALIBC_LBIAS - __YALIBC_LFRAC)

/* The fraction field, the leading bit above it, the exponent field of the value with bits u, and the
   infinity's bits. */
#define __YALIBC_LFRACMASK ((((__yalibc_u128)1) << __YALIBC_LFRAC) - 1)
#define __YALIBC_LHIDDEN (((__yalibc_u128)1) << __YALIBC_LFRAC)
#define __YALIBC_LFIELD(u) ((int)((u) >> (__YALIBC_LFRAC + __YALIBC_LEXPLICIT)) & __YALIBC_LEXPMAX)
#define __YALIBC_LINF (((__yalibc_u128)__YALIBC_LEXPMAX) << (__YALIBC_LFRAC + __YALIBC_LEXPLICIT))

/* A long double and its bits, little-endian. */
union __yalibc_ldbits {
    long double q;
    __yalibc_u128 u;
    unsigned char b[16];
};

/* The magnitude of a finite nonzero long double with bits u as m · 2^e, m with bit LFRAC set:
   subnormals are normalized (__yalibc_unpackl.c). */
__yalibc_u128 __yalibc_unpackl(__yalibc_u128 u, int *e);

/* The value q · 2^e, made negative when neg, rounded once to the nearest long double, ties to even,
   into the subnormals, and answered as its bits; errno is ERANGE as __yalibc_pack sets it
   (__yalibc_packl.c). q is 0 for a zero. */
__yalibc_u128 __yalibc_packl(__yalibc_u128 q, int e, int neg);

/* The binary64 nearest the long double with bits q, ties to even, as its bits, errno ERANGE as
   __yalibc_pack sets it; and the long double a binary64 with bits d is, exactly. A NaN keeps its sign
   and the top of its payload and is quiet (__yalibc_qtod.c, __yalibc_dtoq.c). */
unsigned long long __yalibc_qtod(__yalibc_u128 q);
__yalibc_u128 __yalibc_dtoq(unsigned long long d);

/* The work area of the long double's decimal conversions, __yalibc_format_floatl's digits and
   __yalibc_strtodl's big integers, apart from __yalibc_fpwork so that a program converting no long
   double has none of it (__yalibc_fpworkl.c). A binary128 has at most 11,563 significant digits (the
   greatest value with the least exponent) and a halfway point between two 11,564; an integer has at
   most 4,933. printf's base-10000 limbs, at most 1,234 of them, lie past an integer's digits; strtod's
   two integers, at most 11,565 decimal digits (38,419 bits) and 5^16,531 shifted up by 127 bits
   (38,510), each take half. */
#define __YALIBC_FPWORKL 11584
#define __YALIBC_LLIMBS 4936
extern unsigned char __yalibc_fpworkl[__YALIBC_FPWORKL];

/* strtod's number read one character at a time, as __yalibc_fpbegin, __yalibc_fpdigit and
   __yalibc_fpend (__fp.h) read it, into a long double: __yalibc_strtod.c built again as
   __yalibc_strtodl.c, with a state of its own. __yalibc_fpspeciall answers the bits of a zero (kind 0),
   an infinity (1) or the canonical NaN (2), negative when neg; __yalibc_strtodl is __yalibc_strtod's
   long double, s wide (wchar_t) when is_wide. */
void __yalibc_fpbeginl(int is_hex);
int __yalibc_fpdigitl(int c);
__yalibc_u128 __yalibc_fpendl(long k, int neg, int single);
__yalibc_u128 __yalibc_fpspeciall(int kind, int neg, int single);
__yalibc_u128 __yalibc_strtodl(const char *s, char **end, int single, int is_wide);

#endif

#endif
