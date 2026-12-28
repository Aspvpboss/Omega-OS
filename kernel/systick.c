#include "systick.h"
#include "scheduler.h"


void systick_handler() {
    if(current_process)
        current_process->quantum_remaining -= 0;
    schedule_process();
}


