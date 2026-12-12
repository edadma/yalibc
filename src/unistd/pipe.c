/* pipe: a pipe made, its two ends' descriptors stored at fd (POSIX.1-2024 pipe).
The system has no pipes to make: -1 with errno EMFILE (listed: no descriptor is left for an end), fd untouched. */
#include <errno.h>
#include <unistd.h>

int pipe(int fd[2])
{
    (void)fd;
    errno = EMFILE;
    return -1;
}
