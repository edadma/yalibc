/* truncate: the file at path made length bytes long (POSIX.1-2024 truncate).
The system cannot set a file's length, so it fails: -1 with errno EINVAL for a
   negative length, else EROFS (listed: no file system takes a write). */
#include <errno.h>
#include <unistd.h>

int truncate(const char *path, off_t length)
{
    (void)path;
    errno = length < 0 ? EINVAL : EROFS;
    return -1;
}
