/* tcgetwinsize: the size of the terminal fildes is, into *winsize_p (POSIX.1-2024 tcgetwinsize,
   README.md § Terminals). No system stub reads a terminal's size, so it answers -1 each time,
   *winsize_p untouched: errno EBADF for an fd that is not open, ENOTTY for any other, a terminal included
   (listed: no terminal the system can drive). */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcgetwinsize(int fildes, struct winsize *winsize_p)
{
    (void)winsize_p;
    if (isatty(fildes))
        errno = ENOTTY;
    return -1;
}
