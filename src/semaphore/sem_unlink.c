/* sem_unlink: removes a named semaphore's name (POSIX.1-2024). There is no name space for
   semaphores: it answers -1 with errno ENOENT (listed: no such semaphore). */
#include <semaphore.h>
#include <errno.h>

int sem_unlink(const char *name)
{
    (void)name;
    errno = ENOENT;
    return -1;
}
