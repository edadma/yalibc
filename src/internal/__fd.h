/* What the descriptor functions share. */
#ifndef __YALIBC_FD_H
#define __YALIBC_FD_H

#include <fcntl.h>
#include "__port.h"

/* The descriptors, 0 up, whose flags the library keeps for fcntl: __port.h's
   __YALIBC_CONFIG_FD_FLAGS, or _POSIX_OPEN_MAX's 20 where the port names none. At least 3. */
#ifndef __YALIBC_CONFIG_FD_FLAGS
#define __YALIBC_CONFIG_FD_FLAGS 20
#endif

/* The file status flags a descriptor keeps, F_GETFL's beside the access mode. */
#define __YALIBC_FD_STATUS (O_APPEND | O_NONBLOCK | O_SYNC | O_DSYNC | O_RSYNC)

/* Each kept descriptor's flags: its access mode and file status flags as open's oflag has them, and
   O_CLOEXEC and O_CLOFORK for the descriptor flags FD_CLOEXEC and FD_CLOFORK (__yalibc_fd_flags.c). */
extern int __yalibc_fd_flags[__YALIBC_CONFIG_FD_FLAGS];

/* Records the flags of oflag for fd, which a function opening a file just had from the _open stub,
   in place of all fd had; answers fd. Nothing is recorded for a negative fd or one past the table. */
int __yalibc_fd_opened(int fd, int oflag);

/* Whether fd is open: 0 with errno as it was, or -1 with errno EBADF. Asked of the _isatty stub,
   which says EBADF of a descriptor that is not open and of no other. */
int __yalibc_fd_open(int fd);

/* The file mode creation mask, umask's: the permission bits open and creat take off the mode of a
   file they create. */
extern unsigned int __yalibc_umask;

#endif
