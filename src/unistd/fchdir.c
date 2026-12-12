/* fchdir: would make the directory open at fildes the working directory (POSIX.1-2024 fchdir).
No stub keeps a working directory: answers -1 with errno ENOTDIR, which POSIX lists (no descriptor refers to a directory). */
#include <unistd.h>
#include <errno.h>

int fchdir(int fildes)
{
    errno = ENOTDIR;
    return -1;
}
