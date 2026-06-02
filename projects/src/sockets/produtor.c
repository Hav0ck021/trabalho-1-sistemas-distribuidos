#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../../include/sockets/utils.h"
#include "../../include/sockets/protocol.h"
#include "../../include/sockets/random_generator.h"

#define PORT 5000

int main(int argc, char *argv[])
{
    if (argc != 2)
        return EXIT_FAILURE;

    int count = atoi(argv[1]);

    int socket_fd = create_client("127.0.0.1", PORT);

    srand(time(NULL));

    long current = 1;

    for (int i = 0; i < count; i++)
    {
        current =
            generate_next_number(current);

        send_number(socket_fd,
                    current);

        long result =
            receive_number(socket_fd);

        printf("%ld -> %s\n",
               current,
               result ? "PRIME"
                      : "NOT PRIME");
    }

    send_number(socket_fd, 0);

    return EXIT_SUCCESS;
}