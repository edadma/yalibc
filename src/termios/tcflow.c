/* tcflow: suspends or restarts the terminal fildes's output or input (POSIX.1-2024 tcflow,
   README.md § Terminals). No system stub reaches a terminal's flow, so it answers -1 each time:
   errno EBADF for an fd that is not open, ENOTTY for any other, a terminal included (listed: no
   terminal the system can drive), except EINVAL for a terminal where action is none of TCOOFF,
   TCOON, TCIOFF and TCION. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcflow(int fildes, int action)
{
    if (isatty(fildes))
        errno = action < TCOOFF || action > TCION ? EINVAL : ENOTTY;
    return -1;
}
