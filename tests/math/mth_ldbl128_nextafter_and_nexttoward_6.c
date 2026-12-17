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
    { union { double d; uint64_t u; } v; v.u = 0x3ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x3ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x3ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x3ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0xbfff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x3ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x3ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0xffff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x3ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x3ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff8000000000abULL, 0xc000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x0000000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0xbfff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0xbfff000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0xbffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0xffff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xbff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff8000000000abULL, 0xc000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0x0000000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0x43feffffffffffffULL, 0xf000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0x43feffffffffffffULL, 0xf000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0x43feffffffffffffULL, 0xefffffffffffffffULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0xc3feffffffffffffULL, 0xf000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0xffff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7fefffffffffffffULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff8000000000abULL, 0xc000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x0000000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x8000000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0xffff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0xffff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff8000000000abULL, 0xc000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x0000000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0xffff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x8000000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0xffff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7ffeffffffffffffULL, 0xffffffffffffffffULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0xfff0000000000000ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff8000000000abULL, 0xc000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000001ULL; errno = 0; v.d = nexttoward(v.d, lb(0x0000000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000001ULL; errno = 0; v.d = nexttoward(v.d, lb(0x8000000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000001ULL; errno = 0; v.d = nexttoward(v.d, lb(0x0000000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000001ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000001ULL; errno = 0; v.d = nexttoward(v.d, lb(0x7fff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000001ULL; errno = 0; v.d = nexttoward(v.d, lb(0x3fff000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000001ULL; errno = 0; v.d = nexttoward(v.d, lb(0x8000000000000000ULL, 0x0000000000000001ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    { union { double d; uint64_t u; } v; v.u = 0x7ff0000000000001ULL; errno = 0; v.d = nexttoward(v.d, lb(0xffff000000000000ULL, 0x0000000000000000ULL)); printf("%016llx ", (unsigned long long)v.u); pe(); } nl();
    return 0;
}
