/* rmdir: would remove the empty directory at path (POSIX.1-2024 rmdir). No
   stub removes a directory: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). unlinkat with AT_REMOVEDIR answers through
   it. */
#include <unistd.h>
#include <errno.h>

int rmdir(const char *path)
{
    errno = EROFS;
    return -1;
}
