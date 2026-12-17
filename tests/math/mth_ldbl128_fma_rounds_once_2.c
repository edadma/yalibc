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
    errno = 0; hq(fmal(lb(0xbfdd28bc0f7dfb8aULL, 0xf4a61a7f8fa82e91ULL), lb(0x3fdab7228043cc2bULL, 0x443171d2bea2b9deULL), lb(0x3f47000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbfdd28bc0f7dfb8aULL, 0xf4a61a7f8fa82e91ULL), lb(0x3fdab7228043cc2bULL, 0x443171d2bea2b9deULL), lb(0xbf46000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe11a7f8fa82e91ULL, 0xe8155a62cd769fccULL), lb(0x3ffe71d2bea2b9deULL, 0x236f92074a6d4f55ULL), lb(0x3f6b8377e24cd4bbULL, 0x774070654e1fa880ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe11a7f8fa82e91ULL, 0xe8155a62cd769fccULL), lb(0x3ffe71d2bea2b9deULL, 0x236f92074a6d4f55ULL), lb(0xbf6b8377e24cd4bbULL, 0x774070654e1fa880ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe11a7f8fa82e91ULL, 0xe8155a62cd769fccULL), lb(0x3ffe71d2bea2b9deULL, 0x236f92074a6d4f55ULL), lb(0xbfe0981a6d138189ULL, 0x8ebe97f92ce23b07ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe11a7f8fa82e91ULL, 0xe8155a62cd769fccULL), lb(0x3ffe71d2bea2b9deULL, 0x236f92074a6d4f55ULL), lb(0xbf6f000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe11a7f8fa82e91ULL, 0xe8155a62cd769fccULL), lb(0x3ffe71d2bea2b9deULL, 0x236f92074a6d4f55ULL), lb(0x3f6e000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe15a62cd769fccULL, 0x45d2b7228043cc2bULL), lb(0x403292074a6d4f55ULL, 0x67237fd0af729e40ULL), lb(0x3fa3227521a21aeaULL, 0x95fe7b078dc8d680ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe15a62cd769fccULL, 0x45d2b7228043cc2bULL), lb(0x403292074a6d4f55ULL, 0x67237fd0af729e40ULL), lb(0xbfa3227521a21aeaULL, 0x95fe7b078dc8d680ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe15a62cd769fccULL, 0x45d2b7228043cc2bULL), lb(0x403292074a6d4f55ULL, 0x67237fd0af729e40ULL), lb(0xc0150ffc82062dfdULL, 0x7ad8bfa88f3fc9fbULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe15a62cd769fccULL, 0x45d2b7228043cc2bULL), lb(0x403292074a6d4f55ULL, 0x67237fd0af729e40ULL), lb(0xbfa4000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe15a62cd769fccULL, 0x45d2b7228043cc2bULL), lb(0x403292074a6d4f55ULL, 0x67237fd0af729e40ULL), lb(0x3fa3000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fdab7228043cc2bULL, 0x443171d2bea2b9deULL), lb(0xbffd7fd0af729e40ULL, 0x52727028c64f128fULL), lb(0xbf66aa4013f48fa5ULL, 0xcd2efcdc0a1a43f8ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fdab7228043cc2bULL, 0x443171d2bea2b9deULL), lb(0xbffd7fd0af729e40ULL, 0x52727028c64f128fULL), lb(0x3f66aa4013f48fa5ULL, 0xcd2efcdc0a1a43f8ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fdab7228043cc2bULL, 0x443171d2bea2b9deULL), lb(0xbffd7fd0af729e40ULL, 0x52727028c64f128fULL), lb(0x3fd949314b716c05ULL, 0xdb13921347b83b64ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fdab7228043cc2bULL, 0x443171d2bea2b9deULL), lb(0xbffd7fd0af729e40ULL, 0x52727028c64f128fULL), lb(0x3f68000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fdab7228043cc2bULL, 0x443171d2bea2b9deULL), lb(0xbffd7fd0af729e40ULL, 0x52727028c64f128fULL), lb(0xbf67000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3ffe71d2bea2b9deULL, 0x236f92074a6d4f55ULL), lb(0xc0297028c64f128fULL, 0xfb37e1b64ebdb572ULL), lb(0xbfb6b2cf91015743ULL, 0xbd3dd35069ea4c98ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3ffe71d2bea2b9deULL, 0x236f92074a6d4f55ULL), lb(0xc0297028c64f128fULL, 0xfb37e1b64ebdb572ULL), lb(0x3fb6b2cf91015743ULL, 0xbd3dd35069ea4c98ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3ffe71d2bea2b9deULL, 0x236f92074a6d4f55ULL), lb(0xc0297028c64f128fULL, 0xfb37e1b64ebdb572ULL), lb(0x402909ececb97773ULL, 0xef54afc40833d3ebULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3ffe71d2bea2b9deULL, 0x236f92074a6d4f55ULL), lb(0xc0297028c64f128fULL, 0xfb37e1b64ebdb572ULL), lb(0x3fb8000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3ffe71d2bea2b9deULL, 0x236f92074a6d4f55ULL), lb(0xc0297028c64f128fULL, 0xfb37e1b64ebdb572ULL), lb(0xbfb7000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x403292074a6d4f55ULL, 0x67237fd0af729e40ULL), lb(0x3fc9e1b64ebdb572ULL, 0xb5a94ced5f1df459ULL), lb(0xbf8a7c64c176cf23ULL, 0x250502efabb81100ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x403292074a6d4f55ULL, 0x67237fd0af729e40ULL), lb(0x3fc9e1b64ebdb572ULL, 0xb5a94ced5f1df459ULL), lb(0x3f8a7c64c176cf23ULL, 0x250502efabb81100ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x403292074a6d4f55ULL, 0x67237fd0af729e40ULL), lb(0x3fc9e1b64ebdb572ULL, 0xb5a94ced5f1df459ULL), lb(0xbffd7a3effd73864ULL, 0x354409707fcb75e0ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x403292074a6d4f55ULL, 0x67237fd0af729e40ULL), lb(0x3fc9e1b64ebdb572ULL, 0xb5a94ced5f1df459ULL), lb(0xbf8c000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x403292074a6d4f55ULL, 0x67237fd0af729e40ULL), lb(0x3fc9e1b64ebdb572ULL, 0xb5a94ced5f1df459ULL), lb(0x3f8b000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbffd7fd0af729e40ULL, 0x52727028c64f128fULL), lb(0xbfe64ced5f1df459ULL, 0x6ba8cc072fb09bf4ULL), lb(0x3f725ca0cc342000ULL, 0x9b20618c6456ead0ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbffd7fd0af729e40ULL, 0x52727028c64f128fULL), lb(0xbfe64ced5f1df459ULL, 0x6ba8cc072fb09bf4ULL), lb(0xbf725ca0cc342000ULL, 0x9b20618c6456ead0ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbffd7fd0af729e40ULL, 0x52727028c64f128fULL), lb(0xbfe64ced5f1df459ULL, 0x6ba8cc072fb09bf4ULL), lb(0xbfe4f32686566c70ULL, 0x4d5e1323f5d6ae95ULL))); pe(); nl();
    return 0;
}
