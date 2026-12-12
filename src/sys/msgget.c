/* msgget: the identifier of the message queue of a key, made if asked (POSIX.1-2024). XSI message
   queues are between processes and there is one: none exists and none can be made, and it answers -1
   with errno ENOSPC where msgflg has IPC_CREAT (no room for a new queue's identifier) and ENOENT
   without it (both listed; README.md § Porting: a port with them replaces the four functions together). */
#include <sys/msg.h>
#include <errno.h>

int msgget(key_t key, int msgflg)
{
    (void)key;
    errno = msgflg & IPC_CREAT ? ENOSPC : ENOENT;
    return -1;
}
