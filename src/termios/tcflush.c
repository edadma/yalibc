/* tcflush: throws away what the terminal fildes has received and not handed over, or been given
   and not sent (POSIX.1-2024 tcflush, README.md § Terminals). No system stub reaches a terminal's
   queues, so it answers -1 each time: errno EBADF for an fd that is not open, ENOTTY for any
   other, a terminal included (listed: no terminal the system can drive), except EINVAL for a
   terminal where queue_selector is none of TCIFLUSH, TCOFLUSH and TCIOFLUSH. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcflush(int fildes, int queue_selector)
{
    if (isatty(fildes))
        errno = queue_selector < TCIFLUSH || queue_selector > TCIOFLUSH ? EINVAL : ENOTTY;
    return -1;
}
