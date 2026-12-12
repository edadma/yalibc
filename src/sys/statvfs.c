/* statvfs: would write at buf the status of the file system holding path (POSIX.1-2024 fstatvfs).
No stub tells anything of a file system: answers -1 with errno ENOENT (listed: no file system holds a path), *buf
   untouched. */
#include <sys/statvfs.h>
#include <errno.h>

int statvfs(const char *restrict path, struct statvfs *restrict buf)
{
    errno = ENOENT;
    return -1;
}
