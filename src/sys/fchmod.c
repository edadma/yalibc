/* fchmod: would set the mode of the file open at fildes (POSIX.1-2024 fchmod).
   No stub changes a mode: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int fchmod(int fildes, mode_t mode)
{
    errno = EROFS;
    return -1;
}
