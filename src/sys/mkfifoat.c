/* mkfifoat: mkfifo by a directory descriptor (POSIX.1-2024 mkfifo). No stub
   makes a FIFO: answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int mkfifoat(int fd, const char *path, mode_t mode)
{
    errno = EROFS;
    return -1;
}
