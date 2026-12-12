/* shm_open: opens a shared memory object (POSIX.1-2024). There is none to open and no way to make
   one: it answers -1 with errno ENOSPC where oflag has O_CREAT (no room for a new object) and ENOENT
   without it (both listed; README.md § Porting: a port with shared memory objects
   replaces it and shm_unlink together). */
#include <sys/mman.h>
#include <errno.h>
#include <fcntl.h>

int shm_open(const char *name, int oflag, mode_t mode)
{
    (void)name;
    (void)mode;
    errno = oflag & O_CREAT ? ENOSPC : ENOENT;
    return -1;
}
