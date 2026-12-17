#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <wchar.h>
int main(void) {
    long double a[8], b, c;
    int i, n;
    n = sscanf("1.5 -0.1 0x1.8p1 1e4933 6.5e-4966 nan(x) -inf 3.14159265358979323846264338327950288",
        "%Lf %Le %La %Lg %LF %LE %LA %LG", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6], &a[7]);
    for (i = 0; i < 8; i++) hq(a[i]);
    pd((int16_t)n); nl();
    n = swscanf(L"1.5 -0.1 0x1.8p1 1e4933 6.5e-4966 nan(x) -inf 3.14159265358979323846264338327950288",
        L"%Lf %Le %La %Lg %LF %LE %LA %LG", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6], &a[7]);
    for (i = 0; i < 8; i++) hq(a[i]);
    pd((int16_t)n); nl();
    n = sscanf("12345.6", "%3Lf%Lf", &b, &c);
    hq(b); hq(c); pd((int16_t)n); nl();
    n = sscanf("1.25 2.5", "%*Lf %Lf", &b);
    hq(b); pd((int16_t)n); nl();
    pd((int16_t)sscanf("1e+", "%Lf", &b)); pd((int16_t)sscanf("0x", "%Lf", &b)); pd((int16_t)sscanf("infin", "%Lf", &b)); nl();
    return 0;
}
