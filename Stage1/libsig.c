#include <signal.h>
#include <unistd.h>
#include "sig.h"

/* Register a signal handler */
int signal_register(int signum, void (*fun)(int),
                    struct sigaction *oldact,
                    sigset_t *sa_mask)
{
    struct sigaction act;

    act.sa_handler = fun;

    if (sa_mask)
        act.sa_mask = *sa_mask;
    else
        sigemptyset(&act.sa_mask);

    act.sa_flags = 0;

    return sigaction(signum, &act, oldact);
}

/* Reset the behaviour to default */
int signal_deregister(int signum)
{
    struct sigaction act;

    act.sa_handler = SIG_DFL;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    return sigaction(signum, &act, NULL);
}

/* Restore previous behaviour */
int signal_restore(int signum, struct sigaction *sa)
{
    return sigaction(signum, sa, NULL);
}

/* Ignore a signal */
int signal_ignore(int signum)
{
    struct sigaction act;

    act.sa_handler = SIG_IGN;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    return sigaction(signum, &act, NULL);
}

/* Send a signal to a process */
int signal_send(pid_t pid, int signum)
{
    return kill(pid, signum);
}

