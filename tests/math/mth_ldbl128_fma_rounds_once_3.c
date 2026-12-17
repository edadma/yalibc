#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
static void pe(void) { ps(errno == ERANGE ? "R " : errno == EDOM ? "D " : "0 "); }
static void pl(long long v) { printf("%lld ", v); }

int main(void) {
    int quo, e;
    (void)quo; (void)e;
    errno = 0; hq(fmal(lb(0xbffd7fd0af729e40ULL, 0x52727028c64f128fULL), lb(0xbfe64ced5f1df459ULL, 0x6ba8cc072fb09bf4ULL), lb(0xbf73000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbffd7fd0af729e40ULL, 0x52727028c64f128fULL), lb(0xbfe64ced5f1df459ULL, 0x6ba8cc072fb09bf4ULL), lb(0x3f72000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc0297028c64f128fULL, 0xfb37e1b64ebdb572ULL), lb(0x3fe3cc072fb09bf4ULL, 0x8f2413662bd4f733ULL), lb(0x3f9994dc2c8836e2ULL, 0x731b14b224423b60ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc0297028c64f128fULL, 0xfb37e1b64ebdb572ULL), lb(0x3fe3cc072fb09bf4ULL, 0x8f2413662bd4f733ULL), lb(0xbf9994dc2c8836e2ULL, 0x731b14b224423b60ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc0297028c64f128fULL, 0xfb37e1b64ebdb572ULL), lb(0x3fe3cc072fb09bf4ULL, 0x8f2413662bd4f733ULL), lb(0x400e4ac9cd047d1eULL, 0xbc73831cce93fffdULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc0297028c64f128fULL, 0xfb37e1b64ebdb572ULL), lb(0x3fe3cc072fb09bf4ULL, 0x8f2413662bd4f733ULL), lb(0x3f9d000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc0297028c64f128fULL, 0xfb37e1b64ebdb572ULL), lb(0x3fe3cc072fb09bf4ULL, 0x8f2413662bd4f733ULL), lb(0xbf9c000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fc9e1b64ebdb572ULL, 0xb5a94ced5f1df459ULL), lb(0xbff413662bd4f733ULL, 0x31a6608157284246ULL), lb(0xbf4d7b7b75f24dfeULL, 0xb20c7201afd07b54ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fc9e1b64ebdb572ULL, 0xb5a94ced5f1df459ULL), lb(0xbff413662bd4f733ULL, 0x31a6608157284246ULL), lb(0x3f4d7b7b75f24dfeULL, 0xb20c7201afd07b54ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fc9e1b64ebdb572ULL, 0xb5a94ced5f1df459ULL), lb(0xbff413662bd4f733ULL, 0x31a6608157284246ULL), lb(0x3fbf031b8bd9c26dULL, 0x6912bbabba12aad5ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fc9e1b64ebdb572ULL, 0xb5a94ced5f1df459ULL), lb(0xbff413662bd4f733ULL, 0x31a6608157284246ULL), lb(0x3f4e000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fc9e1b64ebdb572ULL, 0xb5a94ced5f1df459ULL), lb(0xbff413662bd4f733ULL, 0x31a6608157284246ULL), lb(0xbf4d000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbfe64ced5f1df459ULL, 0x6ba8cc072fb09bf4ULL), lb(0x4039608157284246ULL, 0xa2b0a8e19d19e19dULL), lb(0xbfabfab203cc4f9bULL, 0x1c8caab5195ceb80ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbfe64ced5f1df459ULL, 0x6ba8cc072fb09bf4ULL), lb(0x4039608157284246ULL, 0xa2b0a8e19d19e19dULL), lb(0x3fabfab203cc4f9bULL, 0x1c8caab5195ceb80ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbfe64ced5f1df459ULL, 0x6ba8cc072fb09bf4ULL), lb(0x4039608157284246ULL, 0xa2b0a8e19d19e19dULL), lb(0x4020ca6e97bf24aeULL, 0x2ed19a5b47b136baULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbfe64ced5f1df459ULL, 0x6ba8cc072fb09bf4ULL), lb(0x4039608157284246ULL, 0xa2b0a8e19d19e19dULL), lb(0x3faf000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbfe64ced5f1df459ULL, 0x6ba8cc072fb09bf4ULL), lb(0x4039608157284246ULL, 0xa2b0a8e19d19e19dULL), lb(0xbfae000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe3cc072fb09bf4ULL, 0x8f2413662bd4f733ULL), lb(0x3ffea8e19d19e19dULL, 0x3a1283bb58420ce8ULL), lb(0xbf71ba3d8fbaa142ULL, 0xef51178fef78d470ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe3cc072fb09bf4ULL, 0x8f2413662bd4f733ULL), lb(0x3ffea8e19d19e19dULL, 0x3a1283bb58420ce8ULL), lb(0x3f71ba3d8fbaa142ULL, 0xef51178fef78d470ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe3cc072fb09bf4ULL, 0x8f2413662bd4f733ULL), lb(0x3ffea8e19d19e19dULL, 0x3a1283bb58420ce8ULL), lb(0xbfe37dc0a9ce2b72ULL, 0xf84b91f554ce0541ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe3cc072fb09bf4ULL, 0x8f2413662bd4f733ULL), lb(0x3ffea8e19d19e19dULL, 0x3a1283bb58420ce8ULL), lb(0xbf72000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe3cc072fb09bf4ULL, 0x8f2413662bd4f733ULL), lb(0x3ffea8e19d19e19dULL, 0x3a1283bb58420ce8ULL), lb(0x3f71000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbff413662bd4f733ULL, 0x31a6608157284246ULL), lb(0xc00383bb58420ce8ULL, 0x102ff344a272de17ULL), lb(0xbf86d96c25650f7dULL, 0xe35caea6350aa128ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbff413662bd4f733ULL, 0x31a6608157284246ULL), lb(0xc00383bb58420ce8ULL, 0x102ff344a272de17ULL), lb(0x3f86d96c25650f7dULL, 0xe35caea6350aa128ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbff413662bd4f733ULL, 0x31a6608157284246ULL), lb(0xc00383bb58420ce8ULL, 0x102ff344a272de17ULL), lb(0xbff8a11cfed7238dULL, 0xe864c9799d144413ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbff413662bd4f733ULL, 0x31a6608157284246ULL), lb(0xc00383bb58420ce8ULL, 0x102ff344a272de17ULL), lb(0xbf87000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbff413662bd4f733ULL, 0x31a6608157284246ULL), lb(0xc00383bb58420ce8ULL, 0x102ff344a272de17ULL), lb(0x3f86000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x4039608157284246ULL, 0xa2b0a8e19d19e19dULL), lb(0x3fe9f344a272de17ULL, 0xe474e7fb9928f45aULL), lb(0x3fb0cc453e2c6ea6ULL, 0x057d990822a85670ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x4039608157284246ULL, 0xa2b0a8e19d19e19dULL), lb(0x3fe9f344a272de17ULL, 0xe474e7fb9928f45aULL), lb(0xbfb0cc453e2c6ea6ULL, 0x057d990822a85670ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x4039608157284246ULL, 0xa2b0a8e19d19e19dULL), lb(0x3fe9f344a272de17ULL, 0xe474e7fb9928f45aULL), lb(0xc02457bd4f775239ULL, 0x51c3d8234a5fb166ULL))); pe(); nl();
    return 0;
}
