#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "../../include/pipes/utils.h"

void pipe_send_number(int fd, long number)
{
    char buffer[MESSAGE_SIZE];
    
    snprintf(buffer, MESSAGE_SIZE, "%ld", number);
    
    if (write(fd, buffer, MESSAGE_SIZE) == -EXIT_FAILURE)
        exit(EXIT_FAILURE);
}

long pipe_receive_number(int fd)
{
    char buffer[MESSAGE_SIZE];
    
    if (read(fd, buffer, MESSAGE_SIZE) == -EXIT_FAILURE  )
        exit(EXIT_FAILURE);

    return atol(buffer);
}