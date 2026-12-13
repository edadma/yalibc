// fopen (and so freopen) creates a file with mode 0666, and mkstemp and mkostemp with mode 0600, less
// the bits of the file mode creation mask (umask), as open does (POSIX.1-2024 fopen, mkstemp, umask).
// Each line is one mask: 0, 0200 (no write), 0400 (no read), 0777 (neither); and for each way of
// creating a file (fopen w, a, w+, wx; freopen; mkstemp; mkostemp) whether the new file can then be
// opened for reading and for writing by name. mkstemp's file has no group or other bits to lose, so it
// answers as the owner's two. tmpfile, whose file is reopened by name by its own stream, makes one
// under a mask that takes every bit.
#include "test.h"
#include "fd_prelude.h"
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
// Whether p can be opened for reading and for writing; p is removed.
static void acc(const char *p) {
    int r = open(p, O_RDONLY), w = open(p, O_WRONLY);
    pd(r >= 0); pd(w >= 0);
    if (r >= 0) close(r);
    if (w >= 0) close(w);
    unlink(p);
    errno = 0;
}
static void fo(const char *p, const char *m) { FILE *f = fopen(p, m); pd(f != NULL); if (f) fclose(f); acc(p); }
static void line(mode_t mask) {
    char t[] = "XXXXXX";
    FILE *f;
    int fd;
    umask(mask);
    fo("n1", "w"); fo("n2", "a"); fo("n3", "w+"); fo("n4", "wx");
    f = fopen("f", "r"); f = freopen("n5", "w", f); pd(f != NULL); if (f) fclose(f); acc("n5");
    fd = mkstemp(t); pd(fd >= 0); if (fd >= 0) close(fd); acc(t);
    strcpy(t, "XXXXXX"); fd = mkostemp(t, O_APPEND); pd(fd >= 0); if (fd >= 0) close(fd); acc(t);
    eol();
}
int main(void) {
    FILE *f;
    line(0); line(0200); line(0400); line(0777);
    umask(0777); f = tmpfile(); pd(f != NULL); pd(fputs("x", f) >= 0); pd(fclose(f)); eol();
    return 0;
}
