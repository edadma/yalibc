/* mkfifo: would make a FIFO at path (POSIX.1-2024 mkfifo). No stub makes one:
   answers -1 with errno EROFS, which POSIX lists (no file system takes a write). */
#include <sys/stat.h>
#include <errno.h>

int mkfifo(const char *path, mode_t mode)
{
    errno = EROFS;
    return -1;
}
