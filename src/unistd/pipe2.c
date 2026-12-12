/* pipe2: pipe with the ends' flags, O_CLOEXEC, O_CLOFORK and O_NONBLOCK (POSIX.1-2024 pipe2).
The system has no pipes to make: -1 with errno EINVAL where flag holds
   another bit, else EMFILE (listed: no descriptor is left for an end), fd untouched. */
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int pipe2(int fd[2], int flag)
{
    (void)fd;
    errno = flag & ~(O_CLOEXEC | O_CLOFORK | O_NONBLOCK) ? EINVAL : EMFILE;
    return -1;
}
