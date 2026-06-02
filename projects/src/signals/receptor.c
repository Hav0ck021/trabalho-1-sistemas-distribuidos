#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

#include "../../include/signals/handlers.h"

static void configure_signal_handlers(void)
{
    struct sigaction action;

    memset(&action, 0, sizeof(action));

    action.sa_handler = signal_handler;

    sigaction(SIGUSR1, &action, NULL);
    sigaction(SIGUSR2, &action, NULL);
    sigaction(SIGINT, &action, NULL);
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr,
                "Usage: %s <busy|block>\n",
                argv[0]);

        return EXIT_FAILURE;
    }

    configure_signal_handlers();

    printf("Receiver PID: %d\n",
           getpid());

    if (strcmp(argv[1], "busy") == 0)
    {
        while (running)
        {
        }
    }
    else if (strcmp(argv[1], "block") == 0)
    {
        while (running)
        {
            pause();
        }
    }
    else
    {
        fprintf(stderr,
                "Invalid mode.\n");

        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}