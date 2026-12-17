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
    errno = 0; hq(fmal(lb(0x4039608157284246ULL, 0xa2b0a8e19d19e19dULL), lb(0x3fe9f344a272de17ULL, 0xe474e7fb9928f45aULL), lb(0xbfb3000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x4039608157284246ULL, 0xa2b0a8e19d19e19dULL), lb(0x3fe9f344a272de17ULL, 0xe474e7fb9928f45aULL), lb(0x3fb2000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3ffea8e19d19e19dULL, 0x3a1283bb58420ce8ULL), lb(0x4021e7fb9928f45aULL, 0x28231ce725351b21ULL), lb(0xbfaf28e38ebb8b27ULL, 0x551b28af17d043d0ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3ffea8e19d19e19dULL, 0x3a1283bb58420ce8ULL), lb(0x4021e7fb9928f45aULL, 0x28231ce725351b21ULL), lb(0x3faf28e38ebb8b27ULL, 0x551b28af17d043d0ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3ffea8e19d19e19dULL, 0x3a1283bb58420ce8ULL), lb(0x4021e7fb9928f45aULL, 0x28231ce725351b21ULL), lb(0xc02194f362a20a21ULL, 0xff1767435911c638ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3ffea8e19d19e19dULL, 0x3a1283bb58420ce8ULL), lb(0x4021e7fb9928f45aULL, 0x28231ce725351b21ULL), lb(0xbfb0000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3ffea8e19d19e19dULL, 0x3a1283bb58420ce8ULL), lb(0x4021e7fb9928f45aULL, 0x28231ce725351b21ULL), lb(0x3faf000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc00383bb58420ce8ULL, 0x102ff344a272de17ULL), lb(0xc0031ce725351b21ULL, 0x14bee0597067a51cULL), lb(0x3f958968cb69338fULL, 0x37c4d1a71c2789f0ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc00383bb58420ce8ULL, 0x102ff344a272de17ULL), lb(0xc0031ce725351b21ULL, 0x14bee0597067a51cULL), lb(0xbf958968cb69338fULL, 0x37c4d1a71c2789f0ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc00383bb58420ce8ULL, 0x102ff344a272de17ULL), lb(0xc0031ce725351b21ULL, 0x14bee0597067a51cULL), lb(0xc007af81ec506c8cULL, 0xc5c71723207d9260ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc00383bb58420ce8ULL, 0x102ff344a272de17ULL), lb(0xc0031ce725351b21ULL, 0x14bee0597067a51cULL), lb(0xbf96000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc00383bb58420ce8ULL, 0x102ff344a272de17ULL), lb(0xc0031ce725351b21ULL, 0x14bee0597067a51cULL), lb(0x3f95000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe9f344a272de17ULL, 0xe474e7fb9928f45aULL), lb(0xc01ae0597067a51cULL, 0xf5bf313e8dd46b3bULL), lb(0xbf93f65a1dc769d6ULL, 0xd917276751cc2284ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe9f344a272de17ULL, 0xe474e7fb9928f45aULL), lb(0xc01ae0597067a51cULL, 0xf5bf313e8dd46b3bULL), lb(0x3f93f65a1dc769d6ULL, 0xd917276751cc2284ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe9f344a272de17ULL, 0xe474e7fb9928f45aULL), lb(0xc01ae0597067a51cULL, 0xf5bf313e8dd46b3bULL), lb(0x4005d4678f560207ULL, 0xabc3664cb5cde117ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe9f344a272de17ULL, 0xe474e7fb9928f45aULL), lb(0xc01ae0597067a51cULL, 0xf5bf313e8dd46b3bULL), lb(0x3f94000000000000ULL, 0x0000000000000000ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe9f344a272de17ULL, 0xe474e7fb9928f45aULL), lb(0xc01ae0597067a51cULL, 0xf5bf313e8dd46b3bULL), lb(0xbf93000000000000ULL, 0x0000000000000001ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x04ebe7fb9928f45aULL, 0x28231ce725351b21ULL), lb(0x0000313e8dd46b3bULL, 0xf5c8ddb134479faeULL), lb(0x80004c6c61055890ULL, 0x37188e64f817829fULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fe2dc28e5be7387ULL, 0x9082b58926c4c90aULL), lb(0x40016c222047294cULL, 0x5f36078b8aa277abULL), lb(0x3fe06e3100fce6d5ULL, 0xecb668c43058bfc0ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x8e601ce725351b21ULL, 0x14bee0597067a51cULL), lb(0x8000ddb134479faeULL, 0x5ccef742487be4e5ULL), lb(0x80008e64f817829fULL, 0xcd567cbb77e15842ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fc1111471ca9a4eULL, 0x7d1e78fb71f75305ULL), lb(0xbffb1894c6ba5dbfULL, 0xc63c211c9ed6bce2ULL), lb(0x4006b029980f10e4ULL, 0x82f4571ab0229563ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xe4a2e0597067a51cULL, 0xf5bf313e8dd46b3bULL), lb(0x0000f742487be4e5ULL, 0xa0904c6c61055890ULL), lb(0x15127cbb77e15842ULL, 0xcc6b80e1cb36c2e9ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fd8d486bcfd2449ULL, 0x5e1ec9e08f641924ULL), lb(0x40103225daeea2f6ULL, 0x09fd7646b760308dULL), lb(0x402d9e8017d8e687ULL, 0x82095b410378000aULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x0000313e8dd46b3bULL, 0xf5c8ddb134479faeULL), lb(0x80004c6c61055890ULL, 0x37188e64f817829fULL), lb(0xe49880e1cb36c2e9ULL, 0x11ba06b178565b44ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fbf256bda69ea68ULL, 0x5e28765335d74d97ULL), lb(0xbfdf874ff37816a1ULL, 0xa085b83f4e725a9cULL), lb(0x4011a2a66b2e512eULL, 0xc757e110b0979865ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x8000ddb134479faeULL, 0x5ccef742487be4e5ULL), lb(0x80008e64f817829fULL, 0xcd567cbb77e15842ULL), lb(0x1e5106b178565b44ULL, 0xc6be3bb344704843ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0xc03ad1de80dd1edbULL, 0xc52e8fe44a0b92ceULL), lb(0xc005c9488a8a40b0ULL, 0x36c3a695ce3c303fULL), lb(0xbfd82876184de989ULL, 0x7c5c16127cb18564ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x0000f742487be4e5ULL, 0xa0904c6c61055890ULL), lb(0x15127cbb77e15842ULL, 0xcc6b80e1cb36c2e9ULL), lb(0xe6303bb344704843ULL, 0x4c8ba38aa5fc7216ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x3fceeb6f95116412ULL, 0x08efe50e62950679ULL), lb(0x4029b79f0a541653ULL, 0x35d8aabc21919ae6ULL), lb(0xc0285d77e467d688ULL, 0x02297de9de3daf37ULL))); pe(); nl();
    errno = 0; hq(fmal(lb(0x80004c6c61055890ULL, 0x37188e64f817829fULL), lb(0xe49880e1cb36c2e9ULL, 0x11ba06b178565b44ULL), lb(0x734da38aa5fc7216ULL, 0x9abf96e1502e792dULL))); pe(); nl();
    return 0;
}
