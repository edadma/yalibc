/* sigaltstack: there is never an alternate stack, so oss (if not null) is given a null ss_sp, size 0
   and SS_DISABLE. With ss null, or with ss_flags exactly SS_DISABLE, the call succeeds (returns 0).
   Otherwise it answers -1 (POSIX.1-2024 lists EINVAL, ENOMEM and EPERM): errno EINVAL where ss_flags
   has SS_ONSTACK or a bit other than SS_DISABLE (listed), else ENOMEM (no alternate stack is large
   enough, there being none). A handler is called as a function on the stack in use; running it on
   another stack is the port's to do, by supplying its own member. */
#include <signal.h>
#include <stddef.h>
#include <errno.h>

int sigaltstack(const stack_t *restrict ss, stack_t *restrict oss)
{
    if (ss && ss->ss_flags != SS_DISABLE) {
        errno = ss->ss_flags & ~SS_DISABLE ? EINVAL : ENOMEM;
        return -1;
    }
    if (oss) {
        oss->ss_sp = NULL;
        oss->ss_size = 0;
        oss->ss_flags = SS_DISABLE;
    }
    return 0;
}
