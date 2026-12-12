/* mkdirat: mkdir by a directory descriptor (POSIX.1-2024 mkdir). No stub makes
   a directory: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int mkdirat(int fd, const char *path, mode_t mode)
{
    errno = EROFS;
    return -1;
}
