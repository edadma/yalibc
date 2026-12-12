/* link: would give the file at path1 the further name path2 (POSIX.1-2024 link).
No stub makes a link: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <unistd.h>
#include <errno.h>

int link(const char *path1, const char *path2)
{
    errno = EROFS;
    return -1;
}
