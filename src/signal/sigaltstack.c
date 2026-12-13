/* sigaltstack: answers -1 (POSIX.1-2024 lists EINVAL, ENOMEM and EPERM): errno EINVAL where ss is
   not null and its ss_flags has SS_ONSTACK or a bit other than SS_DISABLE (listed), else ENOMEM (no
   alternate stack is large enough, there being none). A handler is called as a function on the
   stack in use; running it on another stack is the port's to do, by supplying its own member. */
#include <signal.h>
#include <errno.h>

int sigaltstack(const stack_t *restrict ss, stack_t *restrict oss)
{
    (void)oss;
    errno = ss && (ss->ss_flags & ~SS_DISABLE) ? EINVAL : ENOMEM;
    return -1;
}
