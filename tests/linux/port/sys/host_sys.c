/* The services behind the Linux port's stubs, over aarch64 Linux's system calls made directly (svc #0,
   the call's number in x8): a statically linked program has no C library beneath yalibc, and a name
   of the system's (write, open, getenv) would bind to yalibc's member of that name. This file
   includes no header but host_sys.h and calls nothing of yalibc's; it holds the program's ELF entry
   too, which keeps the environment for the services alone.

   What a test controls reaches it through the environment the runner starts the program with:

     YALIBC_TEST_ROOT   the directory file paths are served beneath; unset, every path is EACCES
     YALIBC_TEST_TIME   the calendar time at the program's start, seconds since the Epoch; unset,
                        the system's at that moment
     YALIBC_TEST_TTYS   the standard streams that are terminals, of "stdin", "stdout" and "stderr"
                        separated by commas; unset, none
     YALIBC_TEST_HEAP   the bytes of the heap _sbrk hands out; unset, 1048576

   Descriptors are numbered here, not by the system: 0, 1 and 2 are the standard streams and open
   answers the lowest number above them that is free, whatever descriptors the process holds. The
   error numbers are the system's own, which are yalibc's. */
#include "host_sys.h"

/* The system calls' numbers. */
#define SYS_UNLINKAT 35
#define SYS_OPENAT 56
#define SYS_CLOSE 57
#define SYS_LSEEK 62
#define SYS_READ 63
#define SYS_WRITE 64
#define SYS_NEWFSTATAT 79
#define SYS_FSTAT 80
#define SYS_EXIT_GROUP 94
#define SYS_CLOCK_GETTIME 113
#define SYS_MMAP 222
#define SYS_RENAMEAT2 276

/* The system's flags and constants the calls below take. */
#define L_AT_FDCWD (-100)
#define L_AT_SYMLINK_NOFOLLOW 0x100
#define L_O_WRONLY 01
#define L_O_RDWR 02
#define L_O_CREAT 0100
#define L_O_EXCL 0200
#define L_O_TRUNC 01000
#define L_O_APPEND 02000
#define L_S_IFMT 0170000
#define L_S_IFDIR 0040000

/* The longest path the system takes, its null among the bytes. */
#define PATH_MAX 4096

/* The descriptors a program may hold at once, the standard streams among them. */
#define FDS 16

/* struct stat as aarch64 Linux lays it out, 128 bytes; st_mode alone is read. */
struct linux_stat {
    unsigned long dev;
    unsigned long ino;
    unsigned int mode;
    unsigned int nlink;
    unsigned int uid;
    unsigned int gid;
    unsigned long rdev;
    unsigned long pad;
    long size;
    int blksize;
    int pad2;
    long blocks;
    long times[6];
    unsigned int unused[2];
};

/* The host's descriptor behind each of the program's, -1 where it is not open. */
static int host_fd[FDS] = {0, 1, 2, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

/* The process's environment, as the initial stack gave it. */
static char **environment;

/* The system call n: its answer, minus the error number where it fails. */
static long call(long n, long a, long b, long c, long d, long e, long f)
{
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0") = a;
    register long x1 __asm__("x1") = b;
    register long x2 __asm__("x2") = c;
    register long x3 __asm__("x3") = d;
    register long x4 __asm__("x4") = e;
    register long x5 __asm__("x5") = f;

    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5) : "memory");
    return x0;
}

static unsigned long length(const char *s)
{
    unsigned long n = 0;

    while (s[n])
        n++;
    return n;
}

/* The value of the environment's variable name, or a null pointer. */
static const char *variable(const char *name)
{
    char **e;

    for (e = environment; e && *e; e++) {
        const char *v = *e, *n = name;

        while (*n && *v == *n)
            v++, n++;
        if (!*n && *v == '=')
            return v + 1;
    }
    return 0;
}

/* The decimal number s begins with, a sign allowed. */
static long long decimal(const char *s)
{
    long long v = 0;
    int negative = *s == '-';

    if (*s == '-' || *s == '+')
        s++;
    while (*s >= '0' && *s <= '9')
        v = v * 10 + (*s++ - '0');
    return negative ? -v : v;
}

/* The host's descriptor for the program's fd, or -1. */
static int host_of(int fd)
{
    return fd >= 0 && fd < FDS ? host_fd[fd] : -1;
}

/* The system's path for the program's path, written to out (PATH_MAX bytes): the path beneath the
   root. Answers 0, or yalibc's error number: EACCES with no root or for a path that climbs out of
   it, ENOENT for an empty one, ENAMETOOLONG. */
static int resolve(const char *path, char *out)
{
    const char *root = variable("YALIBC_TEST_ROOT"), *p = path;
    unsigned long n, k;

    if (!root || !*root)
        return 13;
    if (!*path)
        return 2;
    while (*p) {
        for (k = 0; p[k] && p[k] != '/'; k++)
            ;
        if (k == 2 && p[0] == '.' && p[1] == '.')
            return 13;
        p += k;
        while (*p == '/')
            p++;
    }
    while (*path == '/')
        path++;
    n = length(root);
    if (n + 1 + length(path) + 1 > PATH_MAX)
        return 36;
    for (k = 0; k < n; k++)
        out[k] = root[k];
    out[n] = '/';
    for (k = 0; path[k]; k++)
        out[n + 1 + k] = path[k];
    out[n + 1 + k] = 0;
    return 0;
}

/* Whether the path's status, or the descriptor's where path is null, is a directory's. */
static int directory(int fd, const char *path)
{
    struct linux_stat st;
    long r = path ? call(SYS_NEWFSTATAT, L_AT_FDCWD, (long)path, (long)&st, L_AT_SYMLINK_NOFOLLOW, 0, 0)
                  : call(SYS_FSTAT, fd, (long)&st, 0, 0, 0, 0);

    return r == 0 && (st.mode & L_S_IFMT) == L_S_IFDIR;
}

long __yalibc_host_sys_read(int fd, void *buf, unsigned long n)
{
    int h = host_of(fd);

    if (h < 0)
        return -9;
    return call(SYS_READ, h, (long)buf, (long)n, 0, 0, 0);
}

long __yalibc_host_sys_write(int fd, const void *buf, unsigned long n)
{
    int h = host_of(fd);

    if (h < 0)
        return -9;
    return call(SYS_WRITE, h, (long)buf, (long)n, 0, 0, 0);
}

int __yalibc_host_sys_open(const char *path, int flags, int mode)
{
    char full[PATH_MAX];
    int e = resolve(path, full), fd, f;
    long h;

    if (e)
        return -e;
    for (fd = 3; fd < FDS && host_fd[fd] >= 0; fd++)
        ;
    if (fd == FDS)
        return -24;
    f = (flags & 3) == 0 ? 0 : (flags & 3) == 1 ? L_O_WRONLY : L_O_RDWR;
    if (flags & 4)
        f |= L_O_CREAT;
    if (flags & 8)
        f |= L_O_TRUNC;
    if (flags & 16)
        f |= L_O_APPEND;
    if (flags & 32)
        f |= L_O_EXCL;
    h = call(SYS_OPENAT, L_AT_FDCWD, (long)full, f, mode & 0777, 0, 0);
    if (h < 0)
        return (int)h;
    /* No descriptor is a directory's: the system opens one for reading, the stub's contract is
       EISDIR. */
    if (directory((int)h, 0)) {
        call(SYS_CLOSE, h, 0, 0, 0, 0, 0);
        return -21;
    }
    host_fd[fd] = (int)h;
    return fd;
}

int __yalibc_host_sys_close(int fd)
{
    int h = host_of(fd);

    if (h < 0)
        return -9;
    host_fd[fd] = -1;
    /* The standard streams' descriptors stay open for the runner to read to their end. */
    return fd > 2 ? (int)call(SYS_CLOSE, h, 0, 0, 0, 0, 0) : 0;
}

long __yalibc_host_sys_lseek(int fd, long offset, int whence)
{
    int h = host_of(fd);

    if (h < 0)
        return -9;
    if (whence < 0 || whence > 2)
        return -22;
    /* The standard streams are a console and never seek, whatever the runner gave the process for
       them (a file of input, /dev/null, a pipe), so a program answers the same however it is run. */
    if (fd <= 2)
        return -29;
    return call(SYS_LSEEK, h, offset, whence, 0, 0, 0);
}

int __yalibc_host_sys_isatty(int fd)
{
    static const char *const names[3] = {"stdin", "stdout", "stderr"};
    const char *t = variable("YALIBC_TEST_TTYS"), *at;

    if (host_of(fd) < 0)
        return -9;
    if (fd > 2 || !t)
        return -25;
    for (at = t; *at; ) {
        const char *n = names[fd], *a = at;

        while (*n && *a == *n)
            a++, n++;
        if (!*n && (*a == ',' || !*a))
            return 1;
        while (*at && *at != ',')
            at++;
        if (*at == ',')
            at++;
    }
    return -25;
}

int __yalibc_host_sys_unlink(const char *path)
{
    char full[PATH_MAX];
    int e = resolve(path, full);

    if (e)
        return -e;
    if (directory(-1, full))
        return -21;
    return (int)call(SYS_UNLINKAT, L_AT_FDCWD, (long)full, 0, 0, 0, 0);
}

int __yalibc_host_sys_rename(const char *from, const char *to)
{
    char a[PATH_MAX], b[PATH_MAX];
    int e = resolve(from, a);

    if (!e)
        e = resolve(to, b);
    if (e)
        return -e;
    return (int)call(SYS_RENAMEAT2, L_AT_FDCWD, (long)a, L_AT_FDCWD, (long)b, 0, 0);
}

/* The program's clock is a count of its own readings and not the system's time, so that a program
   prints the same on every run and a wait of seconds takes none: every reading is later than the
   last, two back to back are one cycle apart, and a wait ends at the reading that reaches it. */
unsigned long long __yalibc_host_sys_clock(void)
{
    static unsigned long long readings;

    return ++readings;
}

long long __yalibc_host_sys_time(void)
{
    static long long start;
    static int known;

    if (!known) {
        const char *t = variable("YALIBC_TEST_TIME");
        long now[2] = {0, 0};

        if (t)
            start = decimal(t);
        else {
            call(SYS_CLOCK_GETTIME, 0, (long)now, 0, 0, 0, 0);
            start = now[0];
        }
        known = 1;
    }
    return start;
}

void __yalibc_host_sys_exit(int status)
{
    call(SYS_EXIT_GROUP, status, 0, 0, 0, 0, 0);
}

void *__yalibc_host_sys_sbrk(long incr)
{
    static char *base, *brk;
    static unsigned long size;

    if (!base) {
        const char *h = variable("YALIBC_TEST_HEAP");
        long m;

        size = h ? (unsigned long)decimal(h) : 1048576UL;
        /* PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS. */
        m = call(SYS_MMAP, 0, (long)size, 3, 0x22, -1, 0);
        if (m < 0 && m > -4096)
            return 0;
        base = brk = (char *)m;
    }
    if (incr < 0 ? -incr > brk - base : (unsigned long)incr > size - (unsigned long)(brk - base))
        return 0;
    brk += incr;
    return brk - incr;
}

void __yalibc_host_start(int argc, char **argv);
void __yalibc_host_sys_enter(long *sp);

/* The initial stack read: argc, then argv's pointers and a null, then the environment's and a null.
   The port's C entry is called as main would be. */
void __yalibc_host_sys_enter(long *sp)
{
    int argc = (int)sp[0];
    char **argv = (char **)(sp + 1);

    environment = argv + argc + 1;
    __yalibc_host_start(argc, argv);
}

/* The program's ELF entry: the stack pointer, 16-byte aligned, at argc; no frame to return to. */
__attribute__((naked)) void _start(void)
{
    __asm__ volatile("mov x29, #0\n\t"
                     "mov x30, #0\n\t"
                     "mov x0, sp\n\t"
                     "bl __yalibc_host_sys_enter\n\t"
                     "brk #0");
}
