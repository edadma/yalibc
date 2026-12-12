/* futimens: would set the access and modification times of the file open at fildes (POSIX.1-2024
   futimens). No stub sets a time: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int futimens(int fildes, const struct timespec times[2])
{
    errno = EROFS;
    return -1;
}
