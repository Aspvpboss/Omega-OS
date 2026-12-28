#include <string.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "systick.h"
#include "superblock.h"
#include "block_allocator.h"
#include "kernel_stdio.h"
#include "elf-loader.h"
#include "context_switch.h"
#include "process.h"

#include "shared/memmap_const.h"
#include "shared/omega_stdlib/include/sys.h"

/* Must match .extern names in context_switch.S (with stack_pointer at offset 0 of process_t) */
volatile process_t *current_process = NULL;
volatile process_t *next_process    = NULL;

int kernel() {

    _init_stdio();
    _init_systick();
    block_init_malloc();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    // waits for me to enable
    omega_getchar();

    boot_superblock_t *sb = (boot_superblock_t *)__superblock_start;
    if (sb->magic != MAGIC_NUMBER) return 1;

    for (u32 i = 0; i < sb->count; i++) {
        boot_entry_t entry;
        memcpy(&entry, &sb->entries[i], sizeof(entry));

        char name_buf[BOOT_NAME_LEN + 1];
        memcpy(name_buf, entry.name, BOOT_NAME_LEN);
        name_buf[BOOT_NAME_LEN] = '\0';

        elf_executable_t elf_exe = {0};
        u32 result = parse_elf_into_exe((const u8 *)entry.flash_addr, entry.size, &elf_exe);

        omega_printf("name: %s - binary size: %u - offset: %u\n", name_buf, elf_exe.size, elf_exe.entry_offset);

        u32 total_size = elf_exe.size + 1024;
        u8 *init_memory = (u8 *)block_malloc(total_size);
        memcpy(init_memory, elf_exe.src, elf_exe.size);

        // Byte-accurate top of stack, aligned down to 4 bytes
        u32 *sp = (u32 *)(((uintptr_t)init_memory + total_size) & ~((uintptr_t)3));

        void (*init_entry)(void) = (void (*)(void))(((uintptr_t)init_memory + elf_exe.entry_offset) | 1);

        // 1. Hardware exception frame (popped automatically by CPU on bx lr)
        *(--sp) = 0x01000000;      // xPSR (Thumb bit 24 MUST be set)
        *(--sp) = (u32)init_entry; // PC   (Task entry function address)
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

        // Set up the process struct and trigger the first switch
        static process_t init_proc;
        init_proc.stack_pointer = sp;
        next_process = &init_proc;

        context_switch();
        while (1)
            tight_loop_contents();

        block_free(init_memory);
    }

    while (1) {
        u32 result = syscall(1, 2, 3);
        omega_printf("Yo Gurt %d: %d\n", result, get_timer());
        sleep_ms(200);
    }

    return 0;
}
