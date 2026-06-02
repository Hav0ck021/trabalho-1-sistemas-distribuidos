#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

#include "../../include/pipes/utils.h"
#include "../../include/pipes/odd.h"
#include "../../include/pipes/random_generator.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr,
                "Usage: %s <count>\n",
                argv[0]);

        return EXIT_FAILURE;
    }

    int count = atoi(argv[1]);

    int pipe_fd[2];

    if (pipe(pipe_fd) == -EXIT_FAILURE)
    {
        fprintf(stderr, "Error creating pipe\n");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();

    if (pid == 0)
    {
        close(pipe_fd[1]);

        while (1)
        {
            long number =
                pipe_receive_number(pipe_fd[0]);

            if (number == 0)
                break;

            printf("%ld -> %s\n", number, is_odd(number) ? "PRIME" : "NOT PRIME");
        }
        close(pipe_fd[0]);
    } else {
        close(pipe_fd[0]);

        srand(time(NULL));

        long current = 1;

        for (int i = 0; i < count; i++)
        {
            current = generate_next_number(current);
            pipe_send_number(pipe_fd[1], current);
        }
        pipe_send_number(pipe_fd[1], 0);
        close(pipe_fd[1]);
        wait(NULL);
    }

    return EXIT_SUCCESS;
}