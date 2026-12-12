/* tcdrain: waits until the output written to the terminal fildes has been sent (POSIX.1-2024
   tcdrain, README.md § Terminals). No system stub reaches a terminal's queues, so it answers -1
   each time: errno EBADF for an fd that is not open, ENOTTY for any other, a terminal included (listed: no
   terminal the system can drive). */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcdrain(int fildes)
{
    if (isatty(fildes))
        errno = ENOTTY;
    return -1;
}
