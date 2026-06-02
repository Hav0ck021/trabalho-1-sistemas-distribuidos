#ifndef UTILS_H
#define UTILS_H

#define MESSAGE_SIZE 20

void pipe_send_number(int fd, long number);
long pipe_receive_number(int fd);

#endif // UTILS_H