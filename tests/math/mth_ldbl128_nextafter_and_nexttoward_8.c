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
    { union { float f; uint32_t u; } v; v.u = 0x00800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x00800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff800000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000001ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x3ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0xbfff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff800000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0xbf800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0xbf800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0xbf800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0xbf800000U; errno = 0; v.f = nexttowardf(v.f, lb(0xbfff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0xbf800000U; errno = 0; v.f = nexttowardf(v.f, lb(0xbfff000000000000ULL, 0x0000000000000001ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0xbf800000U; errno = 0; v.f = nexttowardf(v.f, lb(0xbffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0xbf800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0xbf800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0xbf800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0xbf800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff800000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f7fffffU; errno = 0; v.f = nexttowardf(v.f, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f7fffffU; errno = 0; v.f = nexttowardf(v.f, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f7fffffU; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f7fffffU; errno = 0; v.f = nexttowardf(v.f, lb(0x407efffffe000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f7fffffU; errno = 0; v.f = nexttowardf(v.f, lb(0x407efffffe000000ULL, 0x0000000000000001ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f7fffffU; errno = 0; v.f = nexttowardf(v.f, lb(0x407efffffdffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f7fffffU; errno = 0; v.f = nexttowardf(v.f, lb(0xc07efffffe000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f7fffffU; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f7fffffU; errno = 0; v.f = nexttowardf(v.f, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f7fffffU; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff800000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000001ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x8000000000000000ULL, 0x0000000000000001ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0xffff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800000U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff800000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800001U; errno = 0; v.f = nexttowardf(v.f, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800001U; errno = 0; v.f = nexttowardf(v.f, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800001U; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800001U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800001U; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000001ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800001U; errno = 0; v.f = nexttowardf(v.f, lb(0x8000000000000000ULL, 0x0000000000000001ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800001U; errno = 0; v.f = nexttowardf(v.f, lb(0xffff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800001U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800001U; errno = 0; v.f = nexttowardf(v.f, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x7f800001U; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff800000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3dcccccdU; errno = 0; v.f = nexttowardf(v.f, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3dcccccdU; errno = 0; v.f = nexttowardf(v.f, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3dcccccdU; errno = 0; v.f = nexttowardf(v.f, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3dcccccdU; errno = 0; v.f = nexttowardf(v.f, lb(0x3ffb99999a000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3dcccccdU; errno = 0; v.f = nexttowardf(v.f, lb(0x3ffb99999a000000ULL, 0x0000000000000001ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3dcccccdU; errno = 0; v.f = nexttowardf(v.f, lb(0x3ffb999999ffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3dcccccdU; errno = 0; v.f = nexttowardf(v.f, lb(0xbffb99999a000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3dcccccdU; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3dcccccdU; errno = 0; v.f = nexttowardf(v.f, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    { union { float f; uint32_t u; } v; v.u = 0x3dcccccdU; errno = 0; v.f = nexttowardf(v.f, lb(0x7fff800000000000ULL, 0x0000000000000000ULL)); printf("%08lx ", (unsigned long)v.u); pe(); } nl();
    return 0;
}
