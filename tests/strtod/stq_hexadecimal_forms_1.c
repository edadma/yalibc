#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <wchar.h>
static void sq(const char *s) {
    static wchar_t w[24000];
    char *e; wchar_t *we; long double x, y; int r, wr; size_t i;
    for (i = 0; s[i]; i++) w[i] = (unsigned char)s[i];
    w[i] = 0;
    errno = 0; x = strtold(s, &e); r = errno == ERANGE;
    errno = 0; y = wcstold(w, &we); wr = errno == ERANGE;
    hq(x); pd(r); pd((int16_t)(e - s));
    if (memcmp(&x, &y, sizeof x) || r != wr || we - w != e - s) ps("wcstold differs");
    nl();
}

int main(void) {
    sq("0x1p0");
    sq("0X1P-1");
    sq("0x.8");
    sq("0x1.");
    sq("0x");
    sq("0x.p1");
    sq("0x1p");
    sq("0xg");
    sq("0x1.ffffffffffffffffffffffffffffp16383");
    sq("0x1.ffffffffffffffffffffffffffff8p0");
    sq("0x1.ffffffffffffffffffffffffffff7p0");
    sq("0x1.ffffffffffffffffffffffffffff80000000000001p0");
    return 0;
}
