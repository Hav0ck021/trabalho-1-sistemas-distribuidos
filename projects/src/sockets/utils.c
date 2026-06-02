#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <errno.h>

#include "../../include/sockets/utils.h"

int create_server(int port)
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
        return -1;

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0)
    {
        close(server_fd);
        return -1;
    }

    if (listen(server_fd, 1) < 0)
    {
        close(server_fd);
        return -1;
    }

    return server_fd;
}

int wait_for_client(int server_fd)
{
    int client_fd = accept(server_fd, NULL, NULL);
    return client_fd;
}

int create_client(const char *ip, int port)
{
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0)
        return -1;

    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(port);

    if (inet_pton(AF_INET, ip, &server.sin_addr) <= 0)
    {
        close(socket_fd);
        return -1;
    }

    if (connect(socket_fd, (struct sockaddr*)&server, sizeof(server)) < 0)
    {
        close(socket_fd);
        return -1;
    }

    return socket_fd;
}