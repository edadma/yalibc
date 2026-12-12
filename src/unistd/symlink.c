/* symlink: would make path2 a symbolic link holding path1 (POSIX.1-2024 symlink).
No stub makes one: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <unistd.h>
#include <errno.h>

int symlink(const char *path1, const char *path2)
{
    errno = EROFS;
    return -1;
}
