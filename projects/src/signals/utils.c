#include <signal.h>

#include "../../include/signals/utils.h"

int process_exists(int pid)
{
    return kill(pid, 0) == 0;
}

int send_signal_to_process(int pid, int signal_number)
{
    return kill(pid, signal_number);
}