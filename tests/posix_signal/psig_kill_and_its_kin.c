// getpid is 1. kill to the process itself — its id, 0, -1, minus its id — delivers as raise does;
// signal 0 only checks; another process or group is ESRCH, a number that is no signal EINVAL.
// killpg and pthread_kill (which answers its error) likewise. sigaltstack has no stack to report:
// with ss null or SS_DISABLE it succeeds, giving oss a null ss_sp, size 0 and SS_DISABLE; setting a
// stack is ENOMEM (12) and leaves oss alone, an ss_flags with SS_ONSTACK or a bit other than
// SS_DISABLE EINVAL (22). sigqueue
// delivers with SI_QUEUE and its value; while the signal is blocked each sending is queued and
// delivered oldest first, the lowest signal first, a plain kill beside them adding none; SIGQUEUE_MAX
// (32) may be queued, one more is EAGAIN; sigwaitinfo takes them in the same order; ignoring the
// signal discards the queued ones.
#include "test.h"
#include "fd_prelude.h"
#define nl() eol()
#include <signal.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static void h(int sig) { ps("h"); pd(sig); }
static void info(int sig, siginfo_t *si, void *ctx) { (void)ctx; ps("i"); pd(sig); pd(si->si_code); pd(si->si_value.sival_int); }
int main(void) {
    struct sigaction a;
    sigset_t m, p;
    union sigval v;
    siginfo_t si;
    stack_t ss, os;
    static char stk[MINSIGSTKSZ * 4];
    int r, i;

    pd(getpid()); nl();
    memset(&a, 0, sizeof a); a.sa_handler = h; sigemptyset(&a.sa_mask); sigaction(SIGUSR1, &a, NULL);
    E(kill(getpid(), SIGUSR1)); E(kill(0, SIGUSR1)); E(kill(-1, SIGUSR1)); E(kill(-getpid(), SIGUSR1)); nl();
    E(kill(getpid(), 0)); E(kill(2, 0)); E(kill(2, SIGUSR1)); E(kill(-2, SIGUSR1)); E(kill(1, 16)); E(kill(1, 40));
    E(kill(1, -1)); E(kill(7, 99)); nl();
    E(killpg(1, SIGUSR1)); E(killpg(0, SIGUSR1)); E(killpg(1, 0)); E(killpg(2, SIGUSR1)); E(killpg(-1, SIGUSR1));
    E(killpg(1, 40)); nl();
    errno = 0;
    pd(pthread_kill(1, SIGUSR1)); pd(pthread_kill(1, 0)); pd(pthread_kill(2, SIGUSR1)); pd(pthread_kill(0, 0));
    pd(pthread_kill(1, 16)); pd(errno); nl();
    E(sigaltstack(NULL, NULL));
    os.ss_sp = stk; os.ss_size = 99; os.ss_flags = 0;
    E(sigaltstack(NULL, &os)); pd(os.ss_sp == NULL); pd((int)os.ss_size); pd(os.ss_flags == SS_DISABLE);
    ss.ss_sp = stk; ss.ss_size = sizeof stk;
    os.ss_size = 99;
    ss.ss_flags = 0; E(sigaltstack(&ss, &os)); pd((int)os.ss_size);
    ss.ss_flags = SS_DISABLE; E(sigaltstack(&ss, &os)); pd((int)os.ss_size); pd(os.ss_flags == SS_DISABLE);
    ss.ss_flags = SS_ONSTACK; E(sigaltstack(&ss, NULL)); ss.ss_flags = 4; E(sigaltstack(&ss, NULL));
    ss.ss_flags = SS_DISABLE | 4; E(sigaltstack(&ss, NULL)); nl();

    a.sa_sigaction = info; a.sa_flags = SA_SIGINFO; sigaction(SIGUSR2, &a, NULL); sigaction(SIGRTMIN, &a, NULL);
    v.sival_int = 7; E(sigqueue(1, SIGUSR2, v)); E(kill(1, SIGUSR2)); nl();
    E(sigqueue(1, 0, v)); E(sigqueue(2, SIGUSR2, v)); E(sigqueue(0, SIGUSR2, v)); E(sigqueue(1, 16, v));
    E(sigqueue(1, 40, v)); nl();

    sigemptyset(&m); sigaddset(&m, SIGUSR2); sigaddset(&m, SIGRTMIN); sigprocmask(SIG_BLOCK, &m, NULL);
    v.sival_int = 1; sigqueue(1, SIGRTMIN, v); v.sival_int = 2; sigqueue(1, SIGUSR2, v);
    v.sival_int = 3; sigqueue(1, SIGRTMIN, v); v.sival_int = 4; sigqueue(1, SIGUSR2, v);
    kill(1, SIGUSR2);
    sigpending(&p); pd(sigismember(&p, SIGUSR2)); pd(sigismember(&p, SIGRTMIN));
    sigprocmask(SIG_UNBLOCK, &m, NULL); sigpending(&p); pd(p == 0); nl();

    sigprocmask(SIG_BLOCK, &m, NULL);
    for (i = 0; i < SIGQUEUE_MAX; i++) {
        v.sival_int = 100 + i;
        if (sigqueue(1, i & 1 ? SIGUSR2 : SIGRTMIN, v) != 0) ps("bad ");
    }
    E(sigqueue(1, SIGUSR2, v)); pd(EAGAIN); pd(SIGQUEUE_MAX); nl();
    for (i = 0; i < 3; i++) { pd(sigwaitinfo(&m, &si)); pd(si.si_code); pd(si.si_value.sival_int); }
    nl();
    E(sigqueue(1, SIGUSR2, v)); nl();
    a.sa_handler = SIG_IGN; a.sa_flags = 0; sigaction(SIGUSR2, &a, NULL);
    sigpending(&p); pd(sigismember(&p, SIGUSR2)); pd(sigismember(&p, SIGRTMIN)); nl();
    a.sa_sigaction = info; a.sa_flags = SA_SIGINFO; sigaction(SIGUSR2, &a, NULL);
    kill(1, SIGUSR2);
    sigprocmask(SIG_UNBLOCK, &m, NULL); nl();
    return 0;
}
