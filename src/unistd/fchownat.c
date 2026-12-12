/* fchownat: chown by a directory descriptor (POSIX.1-2024 chown). No stub sets
   an owner or group: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <unistd.h>
#include <errno.h>

int fchownat(int fd, const char *path, uid_t owner, gid_t group, int flag)
{
    errno = EROFS;
    return -1;
}
