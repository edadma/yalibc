/* lchown: chown of a symbolic link itself (POSIX.1-2024 lchown). No stub sets
   an owner or group: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <unistd.h>
#include <errno.h>

int lchown(const char *path, uid_t owner, gid_t group)
{
    errno = EROFS;
    return -1;
}
