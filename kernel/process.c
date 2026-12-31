#include "kernel_stdio.h"
#include "context_switch.h"
#include "block_allocator.h"
#include "process.h"
#include "elf-loader.h"
#include <string.h>

u32 current_pid = 0;

volatile process_table_entry_t process_table[MAX_PROCESSES];

PUBLIC void init_process_table() {
    for(u32 i = 0; i < MAX_PROCESSES; i++) {
        process_table[i].occupied = false;
    }
}

PUBLIC void print_process_table() {
    omega_printf("---Process Table---\n");
    for(u32 i = 0; i < MAX_PROCESSES; i++) {
        if(!process_table[i].occupied) continue;
        omega_printf("pid: %u, quantum remaining: %u\n", process_table[i].process.pid, process_table[i].process.quantum_remaining);
    }
    omega_printf("------------------\n");
}


PUBLIC int create_process(const u32 *elf_start, u32 elf_size, u32 stack_size) {
    
    volatile process_table_entry_t *entry = NULL;
    for(u32 i = 0; i < MAX_PROCESSES; i++) {
        if(!process_table[i].occupied){
            entry = &process_table[i];
            break;
        } 
    }
    if(!entry) return 1;

    elf_executable_t elf_exe = {0};
    if (parse_elf_into_exe((const u8 *)elf_start, elf_size, &elf_exe)) return 1;

    u32 total_size = elf_exe.memsz + stack_size;
    u32 *process_memory = (u32 *)block_malloc(total_size);
    if (!process_memory) return 1;

    if (load_elf_into_memory(&elf_exe, process_memory)) {
        block_free(process_memory);
        return 1;
    }

    u32 *sp = (u32 *)(((uintptr_t)process_memory + total_size) & ~((uintptr_t)3));

    void (*process_entry)(void) = (void (*)(void))(((uintptr_t)process_memory + elf_exe.entry_offset) | 1);

    // 1. Hardware exception frame (popped automatically by CPU on bx lr)
    *(--sp) = 0x01000000;      // xPSR (Thumb bit 24 MUST be set)
    *(--sp) = (u32)process_entry; // PC   (Task entry function address)
    *(--sp) = 0;               // LR   (Return address if the task ever returns)
    *(--sp) = 0;               // R12
    *(--sp) = 0;               // R3
    *(--sp) = 0;               // R2
    *(--sp) = 0;               // R1
    *(--sp) = 0;               // R0

    // 2. Software-saved frame (popped by isr_pendsv)
    // Upper 16 bytes: r8-r11
    *(--sp) = 0; // R11
    *(--sp) = 0; // R10
    *(--sp) = 0; // R9
    *(--sp) = 0; // R8

    // Lower 16 bytes: r4-r7
    *(--sp) = 0; // R7
    *(--sp) = 0; // R6
    *(--sp) = 0; // R5
    *(--sp) = 0; // R4

    entry->process.stack_pointer = sp;
    entry->process.process_memory_start = process_memory;
    entry->process.pid = current_pid++;
    entry->process.sleep_remaining = 0;
    entry->process.state = PROCESS_READY;
    entry->process.quantum_capacity = DEFAULT_QUANTUM;
    entry->process.quantum_remaining = DEFAULT_QUANTUM;
    entry->occupied = true;

    return 0;
}


PUBLIC int kill_process(u32 pid) {

    for(u32 i = 0; i < MAX_PROCESSES; i++) {
        volatile process_table_entry_t *entry = &process_table[i];
        if(!entry->occupied) continue;
        if(entry->process.pid != pid) continue;
        entry->occupied = false;
        block_free(entry->process.process_memory_start);
        break;
    }

    return 0;
}
