/* execl: replaces the process's program with the file at path, its arguments listed (POSIX.1-2024).
   Nothing here loads a program: -1, the process as it was, with errno ENOENT for a path that names
   no file or is empty, EACCES for a directory or a file that is there, none being
   executable here, as access says of X_OK. */
#include <unistd.h>
#include "__exec.h"

int execl(const char *path, const char *arg0, ...)
{
    (void)arg0;
    return __yalibc_exec(path);
}
