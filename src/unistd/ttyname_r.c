/* ttyname_r: the path of the terminal fildes is, into name (POSIX.1-2024 ttyname_r, README.md
   § Terminals). No path names a terminal, so it answers an error number each time, name untouched:
   EBADF for an fd that is not open, ENOTTY for any other, a terminal included (the only listed errors besides ERANGE), there being no
   path to give it. errno
   is left as it was. */
#include <errno.h>
#include <unistd.h>

int ttyname_r(int fildes, char *name, size_t namesize)
{
    int saved = errno, e = ENOTTY;

    (void)name;
    (void)namesize;
    if (!isatty(fildes))
        e = errno;
    errno = saved;
    return e;
}
