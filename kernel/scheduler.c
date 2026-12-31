#include "scheduler.h"
#include "kernel/process.h"
#include "context_switch.h"
#include "kernel_stdio.h"

volatile process_t *current_process = NULL;
volatile process_t *next_process = NULL;

PUBLIC void init_scheduler() {
    
}


PRIVATE inline volatile process_t* get_next_process() {
    volatile static u32 process_index = 0;

    for (u32 i = 0; i < MAX_PROCESSES; i++) {
        process_index++;
        if (process_index >= MAX_PROCESSES) {
            process_index = 0;
        }
        volatile process_table_entry_t *entry = &process_table[process_index];
        if(entry->process.state == PROCESS_SLEEPING) {
            entry->process.sleep_remaining--;
            if(entry->process.sleep_remaining == 0) {
                entry->process.state = PROCESS_READY;
            }
        }
        if(entry->process.state != PROCESS_READY) continue;
        if (entry->occupied && entry->process.quantum_remaining) {
            return &entry->process;
        }
    }

    return NULL;
}


PUBLIC void schedule_process() {
    if(current_process && current_process->quantum_remaining) return;
    volatile process_t *chosen_process = get_next_process();
    if(!chosen_process) return;

    if(current_process == chosen_process) return;
    if(current_process){
        current_process->quantum_remaining = current_process->quantum_capacity;
        current_process->state = PROCESS_READY;
    }
    chosen_process->state = PROCESS_RUNNING;
    next_process = chosen_process;
    
    context_switch();
}
