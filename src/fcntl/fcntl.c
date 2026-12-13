/* fcntl: a command on the file open at fd (POSIX.1-2024 fcntl). Answers
   -1 with errno EBADF for an fd that is not open, and then by command:

   F_GETLK, F_OFD_GETLK      0, the lock's l_type made F_UNLCK: a lock excludes other processes only,
                             and there are none, so none ever blocks the one described
   F_SETLK, F_SETLKW,
   F_OFD_SETLK, F_OFD_SETLKW 0, for the same reason
   F_GETOWN                  0: no process receives the descriptor's signals
   F_GETOWN_EX               0, the owner written as process 0
   F_SETOWN, F_SETOWN_EX     -1, EINVAL: no process or group can be named as the owner
   F_DUPFD, F_DUPFD_CLOEXEC,
   F_DUPFD_CLOFORK           -1, EMFILE: the system cannot duplicate a descriptor, none is free
   F_GETFD                   the descriptor flags, FD_CLOEXEC and FD_CLOFORK: those of O_CLOEXEC and
                             O_CLOFORK at open or openat, or as F_SETFD last set them
   F_SETFD                   0, the descriptor flags set to arg's FD_CLOEXEC and FD_CLOFORK bits
   F_GETFL                   the access mode and the file status flags the fd was opened with —
                             O_APPEND, O_NONBLOCK, O_SYNC, O_DSYNC, O_RSYNC — as F_SETFL last left them
   F_SETFL                   0, the file status flags set to arg's, its access mode and other bits
                             ignored; -1, EINVAL where arg's O_APPEND is not the fd's, which keeps its
                             flags: the _open stub was told O_APPEND at open, and write reaches the
                             stub directly, so no later change could take effect. O_NONBLOCK, O_SYNC,
                             O_DSYNC and O_RSYNC are true of the fd set or clear, the stub's read and
                             write neither waiting on another process nor holding bytes back
   any other                 -1, EINVAL (listed: invalid cmd)

   The flags are those __yalibc_fd_flags keeps, as open, openat, creat, fopen and mkostemp record
   them and close empties them; descriptors 0, 1 and 2 answer O_RDONLY, O_WRONLY and O_WRONLY with no
   other flag until closed. An open fd past the kept ones (__YALIBC_CONFIG_FD_FLAGS, which no opener
   of the library's answers on a port numbering its descriptors below it) has no flags to tell, and
   the four flag commands are EINVAL for it. */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include "__fd.h"

int fcntl(int fd, int cmd, ...)
{
    va_list ap;
    int arg, *p;

    if (__yalibc_fd_open(fd))
        return -1;
    switch (cmd) {
    case F_GETLK:
    case F_OFD_GETLK:
        va_start(ap, cmd);
        va_arg(ap, struct flock *)->l_type = F_UNLCK;
        va_end(ap);
        return 0;
    case F_GETOWN_EX: {
        struct f_owner_ex *o;

        va_start(ap, cmd);
        o = va_arg(ap, struct f_owner_ex *);
        va_end(ap);
        o->type = F_OWNER_PID;
        o->pid = 0;
        return 0;
    }
    case F_SETLK:
    case F_SETLKW:
    case F_OFD_SETLK:
    case F_OFD_SETLKW:
    case F_GETOWN:
        return 0;
    case F_DUPFD:
    case F_DUPFD_CLOEXEC:
    case F_DUPFD_CLOFORK:
        errno = EMFILE;
        return -1;
    case F_GETFD:
    case F_SETFD:
    case F_GETFL:
    case F_SETFL:
        if (fd < 0 || fd >= __YALIBC_CONFIG_FD_FLAGS)
            break;
        p = &__yalibc_fd_flags[fd];
        if (cmd == F_GETFD)
            return (*p & O_CLOEXEC ? FD_CLOEXEC : 0) | (*p & O_CLOFORK ? FD_CLOFORK : 0);
        if (cmd == F_GETFL)
            return *p & (O_ACCMODE | __YALIBC_FD_STATUS);
        va_start(ap, cmd);
        arg = va_arg(ap, int);
        va_end(ap);
        if (cmd == F_SETFD) {
            *p = (*p & ~(O_CLOEXEC | O_CLOFORK)) | (arg & FD_CLOEXEC ? O_CLOEXEC : 0) |
                 (arg & FD_CLOFORK ? O_CLOFORK : 0);
            return 0;
        }
        arg &= __YALIBC_FD_STATUS;
        if ((arg ^ *p) & O_APPEND)
            break;
        *p = (*p & ~__YALIBC_FD_STATUS) | arg;
        return 0;
    }
    errno = EINVAL;
    return -1;
}
