#include "systick.h"
#include "scheduler.h"


PUBLIC void systick_handler() {
    if(current_process)
        current_process->quantum_remaining--;
    schedule_process();
}


