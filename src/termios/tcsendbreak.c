/* tcsendbreak: sends a break on the terminal fildes is (POSIX.1-2024 tcsendbreak, README.md
   § Terminals). No system stub reaches a terminal's line, so it answers -1 each time: errno EBADF
   for an fd that is not open, ENOTTY for any other, a terminal included (listed: no
   terminal the system can drive). */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcsendbreak(int fildes, int duration)
{
    (void)duration;
    if (isatty(fildes))
        errno = ENOTTY;
    return -1;
}
