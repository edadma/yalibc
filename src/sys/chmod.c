/* chmod: would set the mode of the file at path (POSIX.1-2024 chmod). No stub
   changes a mode: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int chmod(const char *path, mode_t mode)
{
    errno = EROFS;
    return -1;
}
