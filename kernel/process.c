#include "context_switch.h"
#include "block_allocator.h"
#include "process.h"
#include "elf-loader.h"
#include <string.h>

u32 current_pid = 0;
volatile process_t *current_process;
volatile process_t *next_process;

volatile process_table_entry_t process_table[MAX_PROCESSES];

int create_process(const u32 *elf_start, u32 elf_size, u32 stack_size) {

    elf_executable_t elf_exe = {0};
    u32 result = parse_elf_into_exe((const u8 *)elf_start, elf_size, &elf_exe);
    if(result) return 1;

    u32 total_size = elf_exe.size + stack_size;
    u8 *process_memory = (u8 *)block_malloc(total_size);
    memcpy(process_memory, elf_exe.src, elf_exe.size);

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

    // process->stack_pointer = sp;
    // next_process = process;

    context_switch();

    return 0;
}


int kill_process(u32 pid) {


    return 0;
}
