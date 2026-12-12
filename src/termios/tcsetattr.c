/* tcsetattr: sets the modes of the terminal fildes is from *termios_p (POSIX.1-2024 tcsetattr,
   README.md § Terminals). No system stub sets a terminal's modes, so it answers -1 each time:
   errno EBADF for an fd that is not open, ENOTTY for any other, a terminal included (listed: no
   terminal the system can drive), except EINVAL for a terminal where optional_actions is none of
   TCSANOW, TCSADRAIN and TCSAFLUSH. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcsetattr(int fildes, int optional_actions, const struct termios *termios_p)
{
    (void)termios_p;
    if (isatty(fildes))
        errno = optional_actions < TCSANOW || optional_actions > TCSAFLUSH ? EINVAL : ENOTTY;
    return -1;
}
