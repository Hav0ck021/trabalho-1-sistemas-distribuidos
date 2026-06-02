#ifndef HANDLERS_H
#define HANDLERS_H

#include <signal.h>

extern volatile sig_atomic_t running;

void signal_handler(int signal_number);

#endif // HANDLERS_H