/* utimes: would set the access and modification times of the file at path, in microseconds
   (POSIX.1-2024 utimes). No stub sets a time: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/time.h>
#include <errno.h>

int utimes(const char *path, const struct timeval times[2])
{
    errno = EROFS;
    return -1;
}
