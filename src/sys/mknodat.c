/* mknodat: mknod by a directory descriptor (POSIX.1-2024 mknod). No stub makes
   a special file: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int mknodat(int fd, const char *path, mode_t mode, dev_t dev)
{
    errno = EROFS;
    return -1;
}
