/* shmget: the identifier of the shared memory segment of a key, made if asked (POSIX.1-2024). XSI
   shared memory is between processes and there is one: no segment exists and none can be made, and
   it answers -1 with errno ENOSPC where shmflg has IPC_CREAT (no room for a new identifier) and
   ENOENT without it (both listed; README.md § Porting: a port with it replaces the four functions
   together). */
#include <sys/shm.h>
#include <errno.h>

int shmget(key_t key, size_t size, int shmflg)
{
    (void)key;
    (void)size;
    errno = shmflg & IPC_CREAT ? ENOSPC : ENOENT;
    return -1;
}
