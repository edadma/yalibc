/* mq_open: opens a message queue, making it if asked (POSIX.1-2024). Message passing is not
   supported: no queue exists and none can be made, and it answers (mqd_t)-1 with errno ENOSPC where oflag has
   O_CREAT (no room for a new queue) and ENOENT without it (both listed); the
   mode and attributes O_CREAT takes are not read (README.md § Porting: a port with message queues
   replaces the ten functions together). */
#include <mqueue.h>
#include <errno.h>
#include <fcntl.h>

mqd_t mq_open(const char *name, int oflag, ...)
{
    (void)name;
    errno = oflag & O_CREAT ? ENOSPC : ENOENT;
    return (mqd_t)-1;
}
