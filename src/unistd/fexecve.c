/* fexecve: execve with the program an open file (POSIX.1-2024). Nothing here loads a program: -1, the
   process as it was, with errno EBADF for an fd that is not open, EACCES for one whose file is
   there, none being executable here, as access says of X_OK. */
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>
#include "__fd.h"

int fexecve(int fd, char *const argv[], char *const envp[])
{
    struct stat st;

    (void)argv;
    (void)envp;
    if (__yalibc_fd_open(fd) == 0 && fstat(fd, &st) == 0)
        errno = EACCES;
    return -1;
}
