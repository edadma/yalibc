/* chown: would set the owner and group of the file at path (POSIX.1-2024 chown).
No stub sets them: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <unistd.h>
#include <errno.h>

int chown(const char *path, uid_t owner, gid_t group)
{
    errno = EROFS;
    return -1;
}
