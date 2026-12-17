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
    sq("0");
    sq("-0");
    sq("1");
    sq("  +3.25e+0x");
    sq("1.");
    sq(".5");
    sq("-.5e-1");
    sq("0.1");
    sq("1e");
    sq("1e+");
    sq(".e1");
    sq("e1");
    sq("+");
    sq("-");
    sq("");
    sq("x1");
    return 0;
}
