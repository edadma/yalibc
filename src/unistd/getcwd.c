/* getcwd: would write the working directory's absolute path at buf, size bytes (POSIX.1-2024 getcwd).
No stub tells the working directory: answers a null pointer with errno
   EACCES (listed: the current directory cannot be searched), buf untouched. realpath of a relative path fails through it. */
#include <unistd.h>
#include <errno.h>

char *getcwd(char *buf, size_t size)
{
    errno = EACCES;
    return (char *)0;
}
