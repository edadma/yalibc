#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
static void pe(void) { ps(errno == ERANGE ? "R " : errno == EDOM ? "D " : "0 "); }
static void pl(long long v) { printf("%lld ", v); }

static int near(long double a, long double b, int bits) { return a == b || fabsl(a - b) <= ldexpl(fabsl(b), -bits); }
static void ck(int ok) { pd((int16_t)ok); }
int main(void) {
    const long double pi = 3.14159265358979323846264338327950288L, big = 1e4000L, tiny = 1e-4000L;
    long double r;
    errno = 0; ck(near(powl(1.5L, 20000), lb(0x6db23070a819deffULL, 0x1b4fee45a2eb0a28ULL), 40)); pe();
    errno = 0; ck(near(powl(0.75L, 30000), lb(0x0f5bd5835b3c5800ULL, 0x3154a16d95fadc9dULL), 40)); pe();
    errno = 0; ck(near(powl(-2, 16001), lb(0xfe80000000000000ULL, 0x0000000000000000ULL), 40)); pe();
    errno = 0; ck(near(powl(2, -16000), lb(0x017f000000000000ULL, 0x0000000000000000ULL), 40)); pe();
    errno = 0; ck(near(powl(10, 400), lb(0x452fb4ec7f91973fULL, 0xf3cb1ccf26fbc178ULL), 40)); pe();
    errno = 0; ck(near(powl(big, 0.5L), lb(0x59f2cf6c9c9bc5f8ULL, 0x84a294e53edc955fULL), 40)); pe();
    errno = 0; ck(near(powl(big, -1.0L), lb(0x0c17387ae70c9e70ULL, 0x0b8049732d11a23dULL), 40)); pe();
    errno = 0; r = powl(10, 5000); ck(r == HUGE_VALL); pe();
    errno = 0; r = powl(10, -5000); ck(r == 0 && !signbit(r)); pe();
    errno = 0; r = powl(-10, -5001); ck(r == 0 && signbit(r)); pe();
    nl();
    errno = 0; ck(near(tgammal(1000), lb(0x6146596c432cd19eULL, 0x9312e079f13bf7bbULL), 30)); pe();
    errno = 0; r = tgammal(-1000.5L); ck(r < 0 && r > -1e-2560L); pe();
    errno = 0; ck(tgammal(2000) == HUGE_VALL); pe();
    errno = 0; ck(near(tgammal(tiny), lb(0x73e6a3750647fcabULL, 0x18c21ab905450cc3ULL), 40)); pe();
    errno = 0; ck(near(lgammal(big), big * (logl(big) - 1), 40)); pe(); pd((int16_t)signgam);
    errno = 0; ck(near(lgammal(-tiny), 4000 * logl(10), 40)); pe(); pd((int16_t)signgam);
    errno = 0; r = lgammal(-big); ck(r == HUGE_VALL); pe();
    nl();
    errno = 0; ck(near(logl(big), 4000 * lb(0x400026bb1bbb5551ULL, 0x582dd4adac5705a6ULL), 40)); pe();
    errno = 0; ck(near(logl(tiny), -4000 * lb(0x400026bb1bbb5551ULL, 0x582dd4adac5705a6ULL), 40)); pe();
    errno = 0; ck(near(log2l(lb(0x0000000000000000ULL, 0x0000000000000001ULL)), -16494, 40)); pe();
    errno = 0; ck(near(log10l(big), 4000, 40)); pe();
    errno = 0; ck(near(log1pl(big), logl(big), 40)); pe();
    errno = 0; ck(log1pl(tiny) == tiny); pe();
    errno = 0; ck(near(expl(logl(big)), big, 28)); pe();
    errno = 0; ck(near(expl(logl(tiny)), tiny, 28)); pe();
    errno = 0; ck(near(exp2l(-16000.5L), lb(0x017e000000000000ULL, 0x0000000000000000ULL) * lb(0x3fff6a09e667f3bcULL, 0xc908b2fb1366ea95ULL), 40)); pe();
    errno = 0; ck(near(expm1l(11000), expl(11000), 40)); pe();
    errno = 0; ck(expl(12000) == HUGE_VALL); pe();
    errno = 0; r = expl(-12000); ck(r == 0); pe();
    errno = 0; r = expl(-11390); ck(r > 0 && r < lb(0x0001000000000000ULL, 0x0000000000000000ULL)); pe();
    errno = 0; ck(expm1l(-12000) == -1); pe();
    errno = 0; ck(exp2l(-16400) == lb(0x0000000040000000ULL, 0x0000000000000000ULL)); pe();
    errno = 0; ck(powl(2, -16400) == lb(0x0000000040000000ULL, 0x0000000000000000ULL)); pe();
    errno = 0; r = exp2l(-16400.5L); ck(r > 0 && r < lb(0x0001000000000000ULL, 0x0000000000000000ULL)); pe();
    nl();
    errno = 0; ck(near(sinhl(11000) / expl(11000), 0.5L, 40)); pe();
    errno = 0; ck(near(coshl(-11000), sinhl(11000), 40)); pe();
    errno = 0; ck(near(asinhl(-big), -logl(2 * big), 40)); pe();
    errno = 0; ck(near(acoshl(big), logl(2 * big), 40)); pe();
    errno = 0; ck(tanhl(tiny) == tiny && atanhl(tiny) == tiny && asinhl(tiny) == tiny); pe();
    errno = 0; ck(sinl(tiny) == tiny && tanl(tiny) == tiny && asinl(tiny) == tiny && atanl(tiny) == tiny); pe();
    errno = 0; ck(cosl(tiny) == 1 && near(acosl(tiny), pi / 2, 40)); pe();
    errno = 0; r = sinl(big); ck(r != r); pe();
    nl();
    errno = 0; ck(near(atan2l(tiny, 1), tiny, 40)); pe();
    errno = 0; ck(near(atan2l(1, big), tiny, 40)); pe();
    errno = 0; ck(near(atan2l(big, big), pi / 4, 40)); pe();
    errno = 0; ck(near(atan2l(-big, -tiny), -pi / 2, 40)); pe();
    errno = 0; ck(near(hypotl(3 * big, 4 * big), 5 * big, 40)); pe();
    errno = 0; ck(near(hypotl(3 * tiny, 4 * tiny), 5 * tiny, 40)); pe();
    errno = 0; ck(hypotl(lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL), lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)) == HUGE_VALL); pe();
    errno = 0; ck(near(cbrtl(lb(0x66ecb8e499a88823ULL, 0x5ea66f6497e3640cULL)), lb(0x4cf8e71b63f3ba7bULL, 0x580af1a52d2a7379ULL), 40)); pe();
    errno = 0; ck(near(cbrtl(-lb(0x006cd5442e58d367ULL, 0x679e06ea95dd4539ULL)), -lb(0x2ace394deab70a01ULL, 0xd8c05045576cb563ULL), 40)); pe();
    errno = 0; ck(near(erfl(tiny), tiny * 2 / sqrtl(pi), 40)); pe();
    errno = 0; r = 900; ck(near(erfcl(30) * expl(r) * 30 * sqrtl(pi), 1 - 1 / (2 * r) + 3 / (4 * r * r) - 15 / (8 * r * r * r), 34)); pe();
    errno = 0; r = erfcl(200); ck(r == 0 && !signbit(r)); pe();
    nl();
    return 0;
}
