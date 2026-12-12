/* sem_open: opens a named semaphore, making it if asked (POSIX.1-2024). There is no name space for
   semaphores: none exists and none can be made, and it answers SEM_FAILED with errno ENOSPC where oflag has
   O_CREAT (no room for a new semaphore) and ENOENT without it (both listed); the
   mode and value O_CREAT takes are not read (README.md § Porting: a port with named semaphores
   replaces sem_open, sem_close and sem_unlink together). */
#include <semaphore.h>
#include <errno.h>
#include <fcntl.h>

sem_t *sem_open(const char *name, int oflag, ...)
{
    (void)name;
    errno = oflag & O_CREAT ? ENOSPC : ENOENT;
    return SEM_FAILED;
}
