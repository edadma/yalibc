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
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 16383)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 16383)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 16383L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 16384)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 16384)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 16384L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 16494)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 16494)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 16494L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16382)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16382)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16382L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16383)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16383)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16383L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16494)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16494)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16494L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16495)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16495)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -16495L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 32766)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 32766)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 32766L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -32767)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -32767)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -32767L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 2147483647)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 2147483647)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), 2147483647L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -2147483647)); pe(); errno = 0; hq(scalbnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -2147483647)); pe(); errno = 0; hq(scalblnl(lb(0xffff000000000000ULL, 0x0000000000000000ULL), -2147483647L * 3)); pe(); nl();
    e = 12345; hq(frexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), &e)); pd((int16_t)e); errno = 0; hq(logbl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL))); pe(); errno = 0; printf("%d ", ilogbl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 0)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 0)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 0L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 1)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 1)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 1L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -1)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -1)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -1L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 113)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 113)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 113L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -113)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -113)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -113L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 16383)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 16383)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 16383L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 16384)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 16384)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 16384L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 16494)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 16494)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 16494L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16382)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16382)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16382L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16383)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16383)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16383L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16494)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16494)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16494L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16495)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16495)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -16495L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 32766)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 32766)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 32766L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -32767)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -32767)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -32767L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 2147483647)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 2147483647)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), 2147483647L * 3)); pe(); nl();
    errno = 0; hq(ldexpl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -2147483647)); pe(); errno = 0; hq(scalbnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -2147483647)); pe(); errno = 0; hq(scalblnl(lb(0x7fff800000000000ULL, 0x0000000000000000ULL), -2147483647L * 3)); pe(); nl();
    return 0;
}
