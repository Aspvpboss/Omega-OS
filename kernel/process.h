#ifndef OMEGA_PROCESS_H
#define OMEGA_PROCESS_H

#include "shared/stdtypes.h"

typedef enum {
    PROCESS_RUNNING,
    PROCESS_READY,
    PROCESS_SLEEPING,
    PROCESS_BLOCKING_IRQ,
} process_state_t;

typedef struct {
    u32 *stack_pointer;
    u32 *process_memory_start;
    process_state_t state;
    u32 pid;
    u32 sleep_remaining;
    u8 quantum_remaining;
    u8 quantum_capacity;
} process_t;

typedef struct {
    process_t process;
    bool occupied;
} process_table_entry_t;

#define MAX_PROCESSES 16

// in milliseconds
#define DEFAULT_QUANTUM 100

extern volatile process_table_entry_t process_table[MAX_PROCESSES];

int create_process(const u32 *elf_start, u32 elf_size, u32 stack_size);
int kill_process(u32 pid);
void init_process_table();
void print_process_table();

#endif
