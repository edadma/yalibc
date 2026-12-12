/* symlinkat: symlink by a directory descriptor (POSIX.1-2024 symlink). No stub
   makes a symbolic link: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <unistd.h>
#include <errno.h>

int symlinkat(const char *path1, int fd, const char *path2)
{
    errno = EROFS;
    return -1;
}
