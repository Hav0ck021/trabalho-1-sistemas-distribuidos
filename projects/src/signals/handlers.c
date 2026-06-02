#include <stdio.h>
#include <signal.h>

#include "../../include/signals/handlers.h"

volatile sig_atomic_t running = 1;

void signal_handler(int signal_number)
{
    switch (signal_number)
    {
        case SIGUSR1:
            printf("[SIGUSR1] User signal 1 received.\n");
            break;

        case SIGUSR2:
            printf("[SIGUSR2] User signal 2 received.\n");
            break;

        case SIGINT:
            printf("[SIGINT] Terminating process.\n");
            running = 0;
            break;

        default:
            printf("[UNKNOWN] Signal %d received.\n",
                   signal_number);
    }
}