/* What the exec functions share. */
#ifndef __YALIBC_EXEC_H
#define __YALIBC_EXEC_H

/* Why the file at path cannot become the process's program, nothing here loading one: -1 with errno
   stat's for a file it does not find (ENOENT for a missing file or an empty path, the port's
   refusals), EACCES for a directory and for any file that is there, none being executable here
   (the answer access gives for X_OK). */
int __yalibc_exec(const char *path);

#endif
