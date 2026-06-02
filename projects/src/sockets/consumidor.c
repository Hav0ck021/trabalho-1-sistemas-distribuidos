#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "../../include/sockets/utils.h"
#include "../../include/sockets/protocol.h"
#include "../../include/sockets/odd.h"

#define PORT 5000

int main(void)
{
    int server_fd = create_server(PORT);
    if (server_fd < 0)
        return EXIT_FAILURE;

    int client_fd = wait_for_client(server_fd);
    if (client_fd < 0)
    {
        close(server_fd);
        return EXIT_FAILURE;
    }

    while (1)
    {
        long number = receive_number(client_fd);
        if (number == 0)
            break;

        int odd = is_odd(number);
        send_number(client_fd, odd);
    }

    close(client_fd);
    close(server_fd);

    return EXIT_SUCCESS;
}
