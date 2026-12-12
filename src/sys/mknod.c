/* mknod: would make a file of the type and device given at path (POSIX.1-2024 mknod).
No stub makes one: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int mknod(const char *path, mode_t mode, dev_t dev)
{
    errno = EROFS;
    return -1;
}
