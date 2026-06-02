#ifndef SOCKETS_UTILS_H
#define SOCKETS_UTILS_H

int create_server(int port);
int wait_for_client(int server_fd);

int create_client(const char *ip, int port);

#endif // SOCKETS_UTILS_H