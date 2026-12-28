#include "scheduler.h"
#include "kernel/process.h"
#include "context_switch.h"

volatile process_t *current_process = NULL;
volatile process_t *next_process = NULL;
u32 process_index = 0;

void schedule_process() {

    if(current_process->quantum_remaining) return; 
    current_process->quantum_remaining = current_process->quantum_capacity;

    process_table_entry_t *entry = NULL;
    for(u32 i = 0; i <= MAX_PROCESSES; i++){
        process_index++;
        if(process_index >= MAX_PROCESSES){
            process_index = 0;
        }
        process_table_entry_t *entry = &process_table[process_index];
        if(entry->occupied && entry->process.quantum_remaining) {
            break;
        } 
    }

    next_process = &entry->process;
    
    context_switch();
}
