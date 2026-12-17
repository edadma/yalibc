/* fmal: x·y + z rounded once (C99 §7.12.13.1, F.9.10.1). Where long double is binary128 (__ldbl.h) it
   is done on the bits as __yalibc_fma does it for doubles: the product's 226 bits and z are each placed
   in 256 bits with the top one at bit 253, the one with the smaller exponent shifted right with every
   bit it loses jammed into its last; the sum or difference is then exact but for that bit, which lies
   far below the rounding place, and __yalibc_packl rounds it once. A NaN operand gives the first NaN,
   quiet; an infinity times zero, or infinities cancelling, a NaN and EDOM; overflow and an inexact tiny
   result set ERANGE. Elsewhere long double has double's format and this is fma. */
#include <math.h>
#include <errno.h>
#include "__ldbl.h"

#if __YALIBC_LDBL_BINARY128
struct w256 {
    __yalibc_u128 hi;
    __yalibc_u128 lo;
};

/* a shifted left by k, 0 to 255. */
static void left(struct w256 *a, int k)
{
    if (k >= 128) {
        a->hi = a->lo << (k - 128);
        a->lo = 0;
    } else if (k) {
        a->hi = a->hi << k | a->lo >> (128 - k);
        a->lo <<= k;
    }
}

/* a shifted right by k, any bit shifted out setting the last one. */
static void right_jam(struct w256 *a, long k)
{
    int lost;

    if (k <= 0)
        return;
    if (k >= 256) {
        lost = a->hi || a->lo;
        a->hi = 0;
        a->lo = (__yalibc_u128)lost;
        return;
    }
    if (k >= 128) {
        lost = a->lo || (k > 128 && a->hi << (256 - k));
        a->lo = a->hi >> (k - 128);
        a->hi = 0;
    } else {
        lost = (a->lo << (128 - k)) != 0;
        a->lo = a->lo >> k | a->hi << (128 - k);
        a->hi >>= k;
    }
    a->lo |= (__yalibc_u128)lost;
}

/* The position of a's top bit; a is not zero. */
static int top(const struct w256 *a)
{
    __yalibc_u128 w = a->hi ? a->hi : a->lo;
    int t = a->hi ? 255 : 127;

    while (!(w >> 120)) {
        w <<= 8;
        t -= 8;
    }
    while (!(w >> 127)) {
        w += w;
        t--;
    }
    return t;
}

long double fmal(long double x, long double y, long double z)
{
    union __yalibc_ldbits a, b, c;
    struct w256 p, q, s;
    __yalibc_u128 mx, my, mz, mid, low, sign;
    unsigned long long xh, xl, yh, yl;
    int ex, ey, ez, sp, sz, t, neg;
    long ep;

    a.u = __yalibc_lbits(x);
    b.u = __yalibc_lbits(y);
    c.u = __yalibc_lbits(z);
    if (__YALIBC_LISNAN(a.u) || __YALIBC_LISNAN(b.u) || __YALIBC_LISNAN(c.u)) {
        a.u = (__YALIBC_LISNAN(a.u) ? a.u : __YALIBC_LISNAN(b.u) ? b.u : c.u) | __YALIBC_LQUIET;
        return a.q;
    }
    sp = (int)((a.u ^ b.u) >> __YALIBC_LSIGN);
    sz = (int)(c.u >> __YALIBC_LSIGN);
    sign = (__yalibc_u128)sp << __YALIBC_LSIGN;
    if (__YALIBC_LFIELD(a.u) == __YALIBC_LEXPMAX || __YALIBC_LFIELD(b.u) == __YALIBC_LEXPMAX) {
        /* An infinite product, unless a factor is 0; less an infinity of the other sign it is
           undefined too. */
        if (!(a.u & __YALIBC_LMAG) || !(b.u & __YALIBC_LMAG) || (__YALIBC_LFIELD(c.u) == __YALIBC_LEXPMAX && sz != sp)) {
            errno = EDOM;
            a.u = __YALIBC_LNAN;
            return a.q;
        }
        a.u = sign | __YALIBC_LINF;
        return a.q;
    }
    if (__YALIBC_LFIELD(c.u) == __YALIBC_LEXPMAX)
        return z;
    /* A zero product is exactly ±0, and adding it is exact: z, or of two zeros -0 only when both
       are. */
    if (!(a.u & __YALIBC_LMAG) || !(b.u & __YALIBC_LMAG)) {
        if (c.u & __YALIBC_LMAG)
            return z;
        c.u &= sign;
        return c.q;
    }

    mx = __yalibc_unpackl(a.u, &ex);
    my = __yalibc_unpackl(b.u, &ey);
    xh = (unsigned long long)(mx >> 64);
    xl = (unsigned long long)mx;
    yh = (unsigned long long)(my >> 64);
    yl = (unsigned long long)my;
    mid = (__yalibc_u128)xh * yl + (__yalibc_u128)xl * yh;
    low = mid << 64;
    p.lo = (__yalibc_u128)xl * yl + low;
    p.hi = (__yalibc_u128)xh * yh + (mid >> 64) + (p.lo < low);
    t = top(&p);
    left(&p, 253 - t);
    ep = (long)ex + ey - (253 - t);
    neg = sp;

    if (!(c.u & __YALIBC_LMAG))
        s = p;
    else {
        mz = __yalibc_unpackl(c.u, &ez);
        q.hi = mz << (253 - 128 - __YALIBC_LFRAC);
        q.lo = 0;
        ez -= 253 - __YALIBC_LFRAC;
        if (ep >= ez)
            right_jam(&q, ep - ez);
        else {
            right_jam(&p, ez - ep);
            ep = ez;
        }
        if (sp == sz) {
            s.lo = p.lo + q.lo;
            s.hi = p.hi + q.hi + (s.lo < p.lo);
        } else {
            if (q.hi > p.hi || (q.hi == p.hi && q.lo > p.lo)) {
                s = p;
                p = q;
                q = s;
                neg = sz;
            }
            s.lo = p.lo - q.lo;
            s.hi = p.hi - q.hi - (p.lo < q.lo);
            if (!s.hi && !s.lo) {
                a.u = 0;
                return a.q;
            }
        }
    }
    /* The top 128 bits of s, the rest jammed into the last. */
    t = top(&s);
    if (t > 127) {
        right_jam(&s, t - 127);
        ep += t - 127;
    } else {
        left(&s, 127 - t);
        ep -= 127 - t;
    }
    a.u = __yalibc_packl(s.lo, (int)ep, neg);
    return a.q;
}
#else
#include "__ldbl_is_dbl.h"

long double fmal(long double x, long double y, long double z)
{
    return fma((double)x, (double)y, (double)z);
}
#endif
