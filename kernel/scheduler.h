#ifndef OMEGA_SCHEDULER
#define OMEGA_SCHEDULER

#include "process.h"


extern volatile process_t *current_process;
extern volatile process_t *next_process;

void schedule_process();
void init_scheduler();
void tick_sleeping_processes(void);

#endif
