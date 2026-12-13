/* fopen: the file at path opened through the _open stub as mode says (C11 §7.21.5.3),
in the first free slot of the table, with a buffer of __YALIBC_BUF bytes from malloc — or
   unbuffered when the heap has no room. Answers the stream, or NULL with errno set: EINVAL for a mode
   that does not start with r, w or a, EMFILE when every slot is taken, or the stub's error — EEXIST
   for an x mode ("wx", "w+x", "ax" …) naming a file that exists. A file it creates is born with mode
   0666 less the bits of the file mode creation mask (umask). The fd's access mode and O_APPEND
   are recorded for fcntl. */
#include <errno.h>
#include <stdlib.h>
#include "__port.h"
#include "__stdio.h"
#include "__fd.h"

/* The flags of r, w and a. */
static const unsigned char opens[] = { O_RDONLY, O_WRONLY | O_CREAT | O_TRUNC, O_WRONLY | O_CREAT | O_APPEND };

FILE *fopen(const char *restrict path, const char *restrict mode)
{
    FILE *f = __yalibc_files;
    int i = 0, o, fd;

    while ("rwa"[i] != *mode)
        if (++i == 3) {
            errno = EINVAL;
            return NULL;
        }
    o = opens[i];
    /* After the first letter, b changes nothing, + opens for both directions, and x makes a mode that
       creates the file fail where it exists already (C11 §7.21.5.3p5; r creates nothing, and its x
       is let pass). */
    while (*++mode)
        if (*mode == '+')
            o = (o & ~3) | O_RDWR;
        else if (*mode == 'x' && o & O_CREAT)
            o |= O_EXCL;
    while (f->flags & (__YALIBC_R | __YALIBC_W))
        if (++f == __yalibc_files + FOPEN_MAX) {
            errno = EMFILE;
            return NULL;
        }
    fd = __yalibc_fd_opened(_open(path, o, 0x1B6 & ~__yalibc_umask), o);
    if (fd < 0)
        return NULL;
    f->fd = fd;
    /* The access mode 0, 1 or 2 is R, W or both; a and a+ append. */
    f->flags = (unsigned)((o & 3) + 1);
    if (o & O_APPEND)
        f->flags |= __YALIBC_APP;
    f->len = 0;
    f->buf = malloc(__YALIBC_BUF);
    if (f->buf) {
        f->flags |= __YALIBC_HEAP;
        f->size = __YALIBC_BUF;
    } else {
        f->flags |= __YALIBC_NBF;
        f->buf = &f->one;
        f->size = 1;
    }
    return f;
}
