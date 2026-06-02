#ifndef SOCKETS_PROTOCOL_H
#define SOCKETS_PROTOCOL_H

#define MESSAGE_SIZE 20

void send_number(int socket_fd, long number);

long receive_number(int socket_fd);

#endif // SOCKETS_PROTOCOL_H