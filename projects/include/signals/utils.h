#ifndef UTILS_H
#define UTILS_H

int process_exists(int pid);
int send_signal_to_process(int pid, int signal_number);

#endif // UTILS_H