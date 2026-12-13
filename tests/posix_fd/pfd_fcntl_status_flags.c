// fcntl's F_GETFL and F_SETFL (POSIX.1-2024 fcntl): F_GETFL answers the access mode the fd was opened
// with — O_RDONLY, O_WRONLY or O_RDWR, through open, creat, fopen and mkostemp alike — and its file
// status flags, O_APPEND, O_NONBLOCK, O_SYNC, O_DSYNC and O_RSYNC, and no creation flag or descriptor
// flag. F_SETFL sets and clears O_NONBLOCK, O_SYNC, O_DSYNC and O_RSYNC, ignoring the access mode and
// the creation flags in its argument, and leaves the descriptor flags alone; O_APPEND stays as the fd
// was opened: an argument whose O_APPEND differs is EINVAL and changes nothing, so writes still go
// where they went, at the offset without it and at the end with it. A closed fd is EBADF, and its
// number opened again has only its new flags. The standard descriptors are open for reading (0) and
// writing (1, 2) with no flag, and F_SETFL works on them as on any other. A command that is none of
// fcntl.h's is still EINVAL. Each F_GETFL prints the access mode (0 O_RDONLY, 1 O_WRONLY, 2 O_RDWR)
// and then 1 for O_APPEND plus 2 O_NONBLOCK, 4 O_SYNC, 8 O_DSYNC, 16 O_RSYNC, 32 any other bit.
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
static void e(long r, int want) { pd((int)r); pd(errno == want); errno = 0; }
static void gl(int fd) {
    int r = fcntl(fd, F_GETFL), m = r & O_ACCMODE;
    if (r < 0) { pd(r); return; }
    pd(m == O_RDONLY ? 0 : m == O_WRONLY ? 1 : m == O_RDWR ? 2 : 9);
    pd((r & O_APPEND ? 1 : 0) + (r & O_NONBLOCK ? 2 : 0) + (r & O_SYNC ? 4 : 0) + (r & O_DSYNC ? 8 : 0) +
       (r & O_RSYNC ? 16 : 0) + (r & ~(O_ACCMODE | O_APPEND | O_NONBLOCK | O_SYNC | O_DSYNC | O_RSYNC) ? 32 : 0));
}
int main(void) {
    char t[] = "tXXXXXX", b[4];
    FILE *f;
    int fd, g;
    errno = 0;
    fd = open("f", O_RDONLY | O_CREAT, 0600); gl(fd); close(fd);
    fd = open("f", O_WRONLY | O_TRUNC | O_CLOEXEC | O_CLOFORK); gl(fd); close(fd);
    fd = open("f", O_RDWR | O_NOCTTY | O_NOFOLLOW); gl(fd); close(fd); pd(errno == 0); eol();
    fd = open("f", O_WRONLY | O_APPEND); gl(fd); close(fd);
    fd = open("f", O_RDONLY | O_NONBLOCK | O_SYNC | O_DSYNC | O_RSYNC); gl(fd); close(fd);
    fd = creat("f", 0600); gl(fd); close(fd);
    f = fopen("f", "a+"); gl(fileno(f)); fclose(f); f = fopen("f", "r"); gl(fileno(f)); fclose(f);
    fd = mkostemp(t, O_APPEND | O_SYNC); gl(fd); close(fd); pd(unlink(t)); pd(errno == 0); eol();
    fd = open("f", O_RDWR);
    pd(fcntl(fd, F_SETFL, O_NONBLOCK | O_SYNC)); gl(fd);
    pd(fcntl(fd, F_SETFL, O_DSYNC | O_RSYNC | O_WRONLY | O_CREAT | O_TRUNC | O_EXCL | O_CLOEXEC)); gl(fd);
    pd(fcntl(fd, F_GETFD)); pd(fcntl(fd, F_SETFL, 0)); gl(fd); pd(errno == 0); eol();
    e(fcntl(fd, F_SETFL, O_APPEND), EINVAL); gl(fd); pd(fcntl(fd, F_SETFD, FD_CLOEXEC)); pd(fcntl(fd, F_SETFL, O_NONBLOCK));
    gl(fd); pd(fcntl(fd, F_GETFD) == FD_CLOEXEC); pd((int)write(fd, "ab", 2)); pd((int)lseek(fd, 0, SEEK_SET));
    pd((int)write(fd, "c", 1)); pd(close(fd)); eol();
    fd = open("f", O_WRONLY | O_APPEND); e(fcntl(fd, F_SETFL, O_NONBLOCK), EINVAL); gl(fd);
    pd(fcntl(fd, F_SETFL, O_APPEND | O_NONBLOCK)); gl(fd); pd((int)lseek(fd, 0, SEEK_SET)); pd((int)write(fd, "d", 1));
    g = fd; pd(close(fd)); e(fcntl(g, F_GETFL), EBADF); e(fcntl(g, F_SETFL, 0), EBADF); eol();
    fd = open("f", O_RDONLY); pd(fd == g); gl(fd); pd((int)read(fd, b, 4)); bytes(b, 3);
    e(fcntl(fd, 17), EINVAL); e(fcntl(fd, -1), EINVAL); close(fd); eol();
    gl(0); gl(1); gl(2); e(fcntl(1, F_SETFL, O_APPEND), EINVAL); pd(fcntl(1, F_SETFL, O_NONBLOCK)); gl(1);
    pd(fcntl(1, F_SETFL, 0)); gl(1); pd(errno == 0); eol();
    return 0;
}
