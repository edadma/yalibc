/* execlp: execl with the file looked for along PATH (POSIX.1-2024). Nothing here loads a program, and
   no directory is searched: file is the path asked, with a slash or without. -1, the process as it
   was, with errno ENOENT for a file that names none or is empty, EACCES for a directory or a
   file that is there — none is executable here, as access says of X_OK, and there is no command
   interpreter to give the file to. */
#include <unistd.h>
#include "__exec.h"

int execlp(const char *file, const char *arg0, ...)
{
    (void)arg0;
    return __yalibc_exec(file);
}
