/* catopen: opens the message catalog `name`. yalibc has no message catalogs, so it answers
   (nl_catd)-1 with errno ENOENT (POSIX.1-2024 catopen lists it: no such catalog). */
#include <errno.h>
#include <nl_types.h>

nl_catd catopen(const char *name, int oflag)
{
    (void)name;
    (void)oflag;
    errno = ENOENT;
    return (nl_catd)-1;
}
