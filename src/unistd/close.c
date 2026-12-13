/* close: the fd closed through the _close stub, its number free for open again (POSIX.1-2024 close).
Answers 0, or -1 with errno EBADF for an fd that is not open, one past
   the stubs' word among them. A stream over the fd is not told: fclose is how a stream's fd is
   closed. The flags kept for fcntl are emptied, so the number opened again has only its new ones. */
#include <errno.h>
#include <unistd.h>
#include "__port.h"
#include "__fd.h"

int close(int fd)
{
    int r;

    if (fd != (__YALIBC_SYS_INT)fd) {
        errno = EBADF;
        return -1;
    }
    r = _close(fd);
    if (r == 0 && fd >= 0 && fd < __YALIBC_CONFIG_FD_FLAGS)
        __yalibc_fd_flags[fd] = 0;
    return r;
}
