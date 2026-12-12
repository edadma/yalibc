/* fchmodat: chmod by a directory descriptor (POSIX.1-2024 chmod). No stub
   changes a mode: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int fchmodat(int fd, const char *path, mode_t mode, int flag)
{
    errno = EROFS;
    return -1;
}
