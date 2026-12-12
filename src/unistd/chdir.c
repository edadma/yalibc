/* chdir: would make path the working directory (POSIX.1-2024 chdir). No stub
   keeps a working directory: answers -1 with errno ENOENT, which POSIX lists (no directory exists to name). A port that has one supplies chdir, fchdir
   and getcwd together. */
#include <unistd.h>
#include <errno.h>

int chdir(const char *path)
{
    errno = ENOENT;
    return -1;
}
