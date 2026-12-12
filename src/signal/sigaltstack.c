/* sigaltstack: answers -1 with errno ENOMEM (POSIX.1-2024 lists EINVAL, ENOMEM and EPERM; no alternate stack
   is large enough, there being none). A
   handler is called as a function on the stack in use; running it on another stack is the port's
   to do, by supplying its own member. */
#include <signal.h>
#include <errno.h>

int sigaltstack(const stack_t *restrict ss, stack_t *restrict oss)
{
    (void)ss;
    (void)oss;
    errno = ENOMEM;
    return -1;
}
