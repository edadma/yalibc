#include "test.h"
#include <math.h>
#include <errno.h>
#include <limits.h>
/* lround, lrint, lroundf and lrintf answer within long's own range, whatever its width, and are a
   range error only past it: the least long and half the greatest are values, 2^(bits-1) is ERANGE. */
static void check(const char *name, long got, long want, int want_erange)
{
    ps(name);
    ps(got == want && (errno == ERANGE) == want_erange ? " ok" : " wrong");
    nl();
    errno = 0;
}
int main(void)
{
    double top = -(double)LONG_MIN;
    float topf = -(float)LONG_MIN;
    long half = LONG_MAX / 2 + 1;

    errno = 0;
    check("lround half", lround(top / 2), half, 0);
    check("lround least", lround((double)LONG_MIN), LONG_MIN, 0);
    (void)lround(top);
    check("lround past", 0, 0, 1);
    check("lrint half", lrint(top / 2), half, 0);
    check("lrint least", lrint((double)LONG_MIN), LONG_MIN, 0);
    (void)lrint(top);
    check("lrint past", 0, 0, 1);
    check("lroundf half", lroundf(topf / 2), half, 0);
    check("lroundf least", lroundf((float)LONG_MIN), LONG_MIN, 0);
    (void)lroundf(topf);
    check("lroundf past", 0, 0, 1);
    check("lrintf half", lrintf(topf / 2), half, 0);
    check("lrintf least", lrintf((float)LONG_MIN), LONG_MIN, 0);
    (void)lrintf(topf);
    check("lrintf past", 0, 0, 1);
    return 0;
}
