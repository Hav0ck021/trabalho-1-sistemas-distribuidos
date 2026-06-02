#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#include "../../include/signals/utils.h"

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr,
                "Usage: %s <PID> <SIGNAL>\n",
                argv[0]);

        return EXIT_FAILURE;
    }

    int pid = atoi(argv[1]);
    int signal_number = atoi(argv[2]);

    if (!process_exists(pid))
    {
        fprintf(stderr,
                "Process %d does not exist.\n",
                pid);

        return EXIT_FAILURE;
    }

    if (send_signal_to_process(pid,
                               signal_number) == -1)
    {
        fprintf(stderr,
                "Failed to send signal: %s\n",
                strerror(errno));

        return EXIT_FAILURE;
    }

    printf("Signal %d sent to process %d.\n",
           signal_number,
           pid);

    return EXIT_SUCCESS;
}