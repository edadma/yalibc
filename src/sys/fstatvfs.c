/* fstatvfs: would write at buf the status of the file system holding the file open at fildes
   (POSIX.1-2024 fstatvfs). No stub tells anything of a file system: answers -1
   with errno EIO (listed: the file system cannot be read), *buf untouched. */
#include <sys/statvfs.h>
#include <errno.h>

int fstatvfs(int fildes, struct statvfs *buf)
{
    errno = EIO;
    return -1;
}
