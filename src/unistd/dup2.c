/* dup2: fd2 made a descriptor for the file open at fd (POSIX.1-2024 dup2).
Where the two are equal it answers fd2 and does nothing, as the page says; the
   system cannot duplicate a descriptor, so any other pair fails. -1 with errno EBADF for an fd that
   is not open or an fd2 that is not one of the system's descriptors (listed: fd2 negative or beyond
   OPEN_MAX; none but the open ones exist). */
#include <errno.h>
#include <unistd.h>
#include "__fd.h"

int dup2(int fd, int fd2)
{
    if (__yalibc_fd_open(fd))
        return -1;
    if (fd2 == fd)
        return fd2;
    errno = EBADF;
    return -1;
}
