/* fchown: would set the owner and group of the file open at fildes (POSIX.1-2024 fchown).
No stub sets them: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <unistd.h>
#include <errno.h>

int fchown(int fildes, uid_t owner, gid_t group)
{
    errno = EROFS;
    return -1;
}
