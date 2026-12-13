/* getcwd: would write the working directory's absolute path at buf, size bytes (POSIX.1-2024 getcwd).
No stub tells the working directory: answers a null pointer, buf untouched, with errno EINVAL where
   size is 0 (listed, shall fail), else EACCES (listed: the current directory cannot be searched).
   realpath of a relative path fails through it. */
#include <unistd.h>
#include <errno.h>

char *getcwd(char *buf, size_t size)
{
    (void)buf;
    errno = size == 0 ? EINVAL : EACCES;
    return (char *)0;
}
