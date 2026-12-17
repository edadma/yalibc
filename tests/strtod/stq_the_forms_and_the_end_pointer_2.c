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
    sq("  \t\n42");
    sq("1.5e4932");
    sq("123456789012345678901234567890123456789");
    sq("0.000000000000000000000000000000000000001");
    sq("inf");
    sq("-INF");
    sq("infinity");
    sq("INFINITYx");
    sq("infin");
    sq("nan");
    sq("-NaN");
    sq("nan()");
    sq("nan(abc_123)");
    sq("nan(");
    sq("nan(a b)");
    sq("-nan(x)y");
    return 0;
}
