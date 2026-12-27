#include <pico/platform/common.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "systick.h"
#include "superblock.h"
#include "block_allocator.h"
#include "kernel_stdio.h"
#include "elf-loader.h"
#include "context_switch.h"

#include "shared/memmap_const.h"
#include "shared/omega_stdlib/include/sys.h"

volatile u32 *stack_pointer = 0;

int kernel() {

    _init_stdio();
    _init_systick();
    block_init_malloc();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    // waits for me to enable
    omega_getchar();

    boot_superblock_t *sb = (boot_superblock_t*)__superblock_start;
    if(sb->magic != MAGIC_NUMBER) return 1;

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
        u32 *init_memory = block_malloc(total_size);
        stack_pointer = init_memory + total_size;
        memcpy(init_memory, elf_exe.src, elf_exe.size);

        void *init_entry = (u32 (*)(void))(((uintptr_t)init_memory + elf_exe.entry_offset) | 1);
        stack_pointer -= sizeof(u32);
        *(u32 *)stack_pointer = (u32)init_entry;

        context_switch();
        while(1)
            tight_loop_contents();

        block_free(init_memory);
    }



    // printf("magic: %x - # entries: %d\n", sb->magic, sb->count);
    while(1){
        u32 result = syscall(1, 2, 3);
        // omega_printf("%d\n", result);
        omega_printf("Yo Gurt %d: %d\n", result, get_timer());
        sleep_ms(200); 
    }

    return 0;
}
