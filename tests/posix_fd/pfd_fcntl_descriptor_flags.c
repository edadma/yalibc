// fcntl's F_GETFD and F_SETFD (POSIX.1-2024 fcntl): a descriptor opened with O_CLOEXEC has
// FD_CLOEXEC, with O_CLOFORK FD_CLOFORK, with both both and with neither none, through open, openat,
// creat and mkostemp alike; F_SETFD sets the flags to its argument's, other bits ignored, and F_GETFD
// answers them after; a closed fd is EBADF, and its number opened again without the flags has none;
// the standard descriptors have none, and F_SETFD sets and clears them there too. Each line prints
// F_GETFD's answer as 1 for FD_CLOEXEC plus 2 for FD_CLOFORK plus 4 for any other bit.
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
static void e(long r, int want) { pd((int)r); pd(errno == want); errno = 0; }
static void gd(int fd) {
    int r = fcntl(fd, F_GETFD);
    pd(r < 0 ? r : (r & FD_CLOEXEC ? 1 : 0) + (r & FD_CLOFORK ? 2 : 0) + (r & ~(FD_CLOEXEC | FD_CLOFORK) ? 4 : 0));
}
int main(void) {
    char t[] = "tXXXXXX";
    int fd, g;
    errno = 0;
    fd = open("f", O_WRONLY | O_CREAT | O_CLOEXEC, 0600); gd(fd); close(fd);
    fd = open("f", O_RDONLY | O_CLOFORK); gd(fd); close(fd);
    fd = open("f", O_RDONLY | O_CLOEXEC | O_CLOFORK); gd(fd); close(fd);
    fd = open("f", O_RDONLY); gd(fd); close(fd); pd(errno == 0); eol();
    fd = openat(AT_FDCWD, "f", O_RDONLY | O_CLOEXEC); gd(fd); close(fd);
    fd = openat(AT_FDCWD, "f", O_RDONLY); gd(fd); close(fd);
    fd = creat("f", 0600); gd(fd); close(fd);
    fd = mkostemp(t, O_CLOEXEC); gd(fd); close(fd); pd(unlink(t)); pd(errno == 0); eol();
    fd = open("f", O_RDONLY);
    pd(fcntl(fd, F_SETFD, FD_CLOEXEC)); gd(fd); pd(fcntl(fd, F_SETFD, FD_CLOFORK)); gd(fd);
    pd(fcntl(fd, F_SETFD, FD_CLOEXEC | FD_CLOFORK | 0x100)); gd(fd); pd(fcntl(fd, F_SETFD, 0)); gd(fd);
    pd(errno == 0); eol();
    pd(fcntl(fd, F_SETFD, FD_CLOEXEC | FD_CLOFORK)); g = fd; pd(close(fd));
    e(fcntl(g, F_GETFD), EBADF); e(fcntl(g, F_SETFD, 0), EBADF);
    fd = open("f", O_RDONLY); pd(fd == g); gd(fd); close(fd); eol();
    gd(0); gd(1); gd(2); pd(fcntl(2, F_SETFD, FD_CLOEXEC | FD_CLOFORK)); gd(2); pd(fcntl(2, F_SETFD, 0)); gd(2);
    pd(errno == 0); eol();
    return 0;
}
