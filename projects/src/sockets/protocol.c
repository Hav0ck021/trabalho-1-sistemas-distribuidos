#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "../../include/sockets/protocol.h"

static ssize_t full_write(int fd, const void *buf, size_t count)
{
    const char *p = buf;
    size_t left = count;
    while (left > 0)
    {
        ssize_t written = write(fd, p, left);
        if (written <= 0)
        {
            if (errno == EINTR)
                continue;
            return -1;
        }
        left -= written;
        p += written;
    }
    return count;
}

static ssize_t full_read(int fd, void *buf, size_t count)
{
    char *p = buf;
    size_t left = count;
    while (left > 0)
    {
        ssize_t r = read(fd, p, left);
        if (r == 0)
            break; // EOF
        if (r < 0)
        {
            if (errno == EINTR)
                continue;
            return -1;
        }
        left -= r;
        p += r;
    }
    return (ssize_t)(count - left);
}

void send_number(int socket_fd, long number)
{
    char buffer[MESSAGE_SIZE];
    memset(buffer, 0, MESSAGE_SIZE);

    snprintf(buffer, MESSAGE_SIZE, "%ld", number);
    full_write(socket_fd, buffer, MESSAGE_SIZE);
}

long receive_number(int socket_fd)
{
    char buffer[MESSAGE_SIZE];
    memset(buffer, 0, MESSAGE_SIZE);

    ssize_t n = full_read(socket_fd, buffer, MESSAGE_SIZE);
    if (n <= 0)
        return 0;

    return atol(buffer);
}