/* utimensat: would set the access and modification times of the file at path (POSIX.1-2024 futimens).
No stub sets a time: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int utimensat(int fd, const char *path, const struct timespec times[2], int flag)
{
    errno = EROFS;
    return -1;
}
