/* ttyname: the path of the terminal fildes is (POSIX.1-2024 ttyname, README.md § Terminals). No
   path names a terminal, so it answers a null pointer each time, errno EBADF for an fd that is not
   open, ENOTTY (the only listed error besides EBADF) for any other, a terminal included,
   there being no path to give it. */
#include <errno.h>
#include <unistd.h>

char *ttyname(int fildes)
{
    if (isatty(fildes))
        errno = ENOTTY;
    return 0;
}
