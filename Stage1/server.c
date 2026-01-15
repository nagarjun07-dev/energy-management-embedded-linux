#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include "sig.h"

void sig(int signum)
{
    printf("Received signal %d\n", signum);
}

int main()
{
    struct sigaction oldact;

    /* Register handler for SIGINT */
    signal_register(SIGINT, sig, &oldact, NULL);

    printf("Server running... Press Ctrl+C\n");

    while (1)
        pause();   // Wait for signals

    return 0;
}

