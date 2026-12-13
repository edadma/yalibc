/* __yalibc_fd_flags: the flags of descriptors 0 to __YALIBC_CONFIG_FD_FLAGS - 1, kept for fcntl's
   F_GETFD, F_SETFD, F_GETFL and F_SETFL, and __yalibc_fd_opened, which open, openat, creat, fopen
   and mkostemp record a new descriptor's with. Each opener writes its entry whole and close empties
   it, so a number used again starts with only the flags it was opened with. The standard descriptors,
   which no opener here makes, start as the streams over them use them: 0 open for reading, 1 and 2
   for writing, with no file status flag and no descriptor flag. A program that opens files links this
   member and not fcntl. */
#include "__fd.h"

int __yalibc_fd_flags[__YALIBC_CONFIG_FD_FLAGS] = { O_RDONLY, O_WRONLY, O_WRONLY };

int __yalibc_fd_opened(int fd, int oflag)
{
    if (fd >= 0 && fd < __YALIBC_CONFIG_FD_FLAGS)
        __yalibc_fd_flags[fd] = oflag & (O_ACCMODE | __YALIBC_FD_STATUS | O_CLOEXEC | O_CLOFORK);
    return fd;
}
