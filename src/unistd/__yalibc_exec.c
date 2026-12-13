/* __yalibc_exec: the answer every exec function naming a file gives (__exec.h; POSIX.1-2024 exec's
   errors). The file is asked for with stat, which opens it through the _open stub: a file it does
   not find leaves stat's errno, and the stub's EISDIR, a directory's, becomes EACCES, as does any
   file that is there — none is executable here, which is what access answers for X_OK. */
#include <errno.h>
#include <sys/stat.h>
#include "__exec.h"

int __yalibc_exec(const char *path)
{
    struct stat st;

    if (stat(path, &st) == 0 || errno == EISDIR)
        errno = EACCES;
    return -1;
}
