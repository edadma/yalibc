/* mkdir: would make a directory at path (POSIX.1-2024 mkdir). No stub makes
   one: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int mkdir(const char *path, mode_t mode)
{
    errno = EROFS;
    return -1;
}
