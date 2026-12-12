/* semget: the identifier of the semaphore set of a key, made if asked (POSIX.1-2024). XSI semaphores
   are between processes and there is one: no set exists and none can be made, and it answers -1 with
   errno ENOSPC where semflg has IPC_CREAT (no room for a new set) and ENOENT without it (both
   listed; README.md § Porting: a port with them replaces the three functions together). */
#include <sys/sem.h>
#include <errno.h>

int semget(key_t key, int nsems, int semflg)
{
    (void)key;
    (void)nsems;
    errno = semflg & IPC_CREAT ? ENOSPC : ENOENT;
    return -1;
}
