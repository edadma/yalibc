/* dbm_open: opens a database (POSIX.1-2024 dbm_open, README.md § Databases and loading). No port
   keeps database files: a null pointer with errno ENOENT, whatever the file and flags (POSIX.1-2024 defines
   no errors for dbm_open; ENOENT is open's, no such file). */
#include <ndbm.h>
#include <errno.h>

DBM *dbm_open(const char *file, int open_flags, mode_t file_mode)
{
    (void)file;
    (void)open_flags;
    (void)file_mode;
    errno = ENOENT;
    return 0;
}
