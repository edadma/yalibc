/* posix_openpt: -1 with errno EAGAIN (POSIX.1-2024: "pseudo-terminal resources are exhausted", a
   listed error): no
   port's stub opens a pseudo-terminal. A port with terminals replaces it with grantpt, unlockpt,
   ptsname and ptsname_r (README.md § Porting). */
#include <stdlib.h>
#include <errno.h>

int posix_openpt(int oflag)
{
    (void)oflag;
    errno = EAGAIN;
    return -1;
}
