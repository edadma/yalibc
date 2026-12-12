/* tcgetattr: the modes of the terminal fildes is, into *termios_p (POSIX.1-2024 tcgetattr,
   README.md § Terminals). No system stub reads a terminal's modes, so it answers -1 each time,
   *termios_p untouched: errno EBADF for an fd that is not open, ENOTTY for any other, a terminal included
   (listed: no terminal the system can drive). */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcgetattr(int fildes, struct termios *termios_p)
{
    (void)termios_p;
    if (isatty(fildes))
        errno = ENOTTY;
    return -1;
}
