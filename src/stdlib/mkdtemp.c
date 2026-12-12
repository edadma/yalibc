/* mkdtemp: would make a directory under a name written over template's XXXXXX (POSIX.1-2024 mkdtemp).
No stub makes a directory: answers a null pointer with errno EROFS (listed on mkdir's page,
   to which mkdtemp's errors refer; no file system takes a write), template untouched. */
#include <stdlib.h>
#include <errno.h>

char *mkdtemp(char *template)
{
    errno = EROFS;
    return NULL;
}
