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
    errno = 0; hq(fmal(lb(0xc01f4099ad9ad7bdULL, 0x9f782706f9a73088ULL), lb(0xc011bbc55da980faULL, 0x7b27308bceb13341ULL), lb(0xc02bc54f45f4005bULL, 0x505d7140886fb64eULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x80008e64f817829fULL, 0xcd567cbb77e15842ULL), lb(0x1e5106b178565b44ULL, 0xc6be3bb344704843ULL), lb(0x1b3796e1502e792dULL, 0x3b656fd000e12138ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbfc4829244ad01ccULL, 0x35b6155d7971062bULL), lb(0x3fd541950ac91955ULL, 0x302b658d9acb2040ULL), lb(0xbfc5b8a5f0260772ULL, 0xf1034a2f39225e59ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x15127cbb77e15842ULL, 0xcc6b80e1cb36c2e9ULL), lb(0xe6303bb344704843ULL, 0x4c8ba38aa5fc7216ULL), lb(0x00006fd000e12138ULL, 0x2999e33bc40d2027ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe970e8c476d76fULL, 0x34cb1983ccc670d2ULL), lb(0xc0267696d6e30654ULL, 0xb5f8cd64fc574a13ULL), lb(0xc0059194a0d8af7dULL, 0xdf37bd9afc4e5d48ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xe49880e1cb36c2e9ULL, 0x11ba06b178565b44ULL), lb(0x734da38aa5fc7216ULL, 0x9abf96e1502e792dULL), lb(0xdbb9e33bc40d2027ULL, 0x4914e74d3b5c812aULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbfd0750f17cc4216ULL, 0x7a199f5379e6092dULL), lb(0x4029de6e386f3027ULL, 0x042cc0bba689512aULL), lb(0x3fc305006404ae6cULL, 0xfeb2c1ac739dbe4bULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x1e5106b178565b44ULL, 0xc6be3bb344704843ULL), lb(0x1b3796e1502e792dULL, 0x3b656fd000e12138ULL), lb(0xa6ade74d3b5c812aULL, 0xc1ad3416f0300bb1ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x4015fadec4ebda71ULL, 0x2f1dd45545fff62cULL), lb(0x3fc1d1c4e2a1373eULL, 0xa4d299aa573bf935ULL), lb(0x40230911db540f6fULL, 0x774b0e76287148d2ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xe6303bb344704843ULL, 0x4c8ba38aa5fc7216ULL), lb(0x00006fd000e12138ULL, 0x2999e33bc40d2027ULL), lb(0x00003416f0300bb1ULL, 0xbb8ed63b5fab5e6cULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xbfe52fe09105c770ULL, 0xb4eb3c2ca78c1fffULL), lb(0x4003aab39353df49ULL, 0x93070d161a67f824ULL), lb(0xc00e55db902799f6ULL, 0x712cb09a97ec9b8dULL))); pe(); nl();
    return 0;
}
