#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <wchar.h>
int main(void) {
    wchar_t w[200]; char n[200]; int i, k;
    static const wchar_t *const wf[] = { L"[%Le]", L"[%.36Lg]", L"[%La]", L"[%+020.5Lf]", L"[%LA]" };
    static const char *const nf[] = { "[%Le]", "[%.36Lg]", "[%La]", "[%+020.5Lf]", "[%LA]" };
    for (i = 0; i < 5; i++) {
        int a = swprintf(w, 200, wf[i], 123.456L), b = snprintf(n, sizeof n, nf[i], 123.456L);
        for (k = 0; k <= b && (wchar_t)(unsigned char)n[k] == w[k]; k++)
            ;
        printf("%s %d\n", n, a == b && k == b + 1);
    }
    return 0;
}
