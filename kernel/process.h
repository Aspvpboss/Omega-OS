#ifndef OMEGA_PROCESS_H
#define OMEGA_PROCESS_H

#include "shared/stdtypes.h"

typedef struct {
    u32 *stack_pointer;
    u32 pid;
} process_t;

typedef struct {
    process_t process;
    bool occupied;
} process_table_entry_t;

#define MAX_PROCESSES 32

extern volatile process_t *current_process;
extern volatile process_t *next_process;
extern volatile process_table_entry_t process_table[MAX_PROCESSES];

int create_process(const u32 *elf_start, u32 elf_size, u32 stack_size);
int kill_process(u32 pid);

#endif
