/* pututxline: writes an entry to the user accounting database (POSIX.1-2024 pututxline, README.md
   § Databases and loading). No port keeps the database: a null pointer with errno EPERM (the one listed error: no process may write it), the entry
   not written. */
#include <utmpx.h>
#include <errno.h>

struct utmpx *pututxline(const struct utmpx *utmpx)
{
    (void)utmpx;
    errno = EPERM;
    return 0;
}
