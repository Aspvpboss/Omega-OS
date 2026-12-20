#include <string.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "systick.h"
#include "superblock.h"
#include "block_allocator.h"
#include "kernel_stdio.h"
#include "elf-loader.h"

#include "shared/memmap_const.h"
#include "shared/omega_stdlib/include/sys.h"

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
        u32 result = parse_elf_into_exe((const u8*)entry.flash_addr, entry.size, &elf_exe);
        omega_printf("name: %s - binary size: %u - offset: %u\n", name_buf, elf_exe.size, elf_exe.entry_offset);
        u8 *init_memory = block_malloc(elf_exe.size);
        memcpy(init_memory, elf_exe.src, elf_exe.size);
        uintptr_t init_func = ((uintptr_t)init_memory + elf_exe.entry_offset) | 1;
        __asm__ volatile (
            "mov r4, r9\n\t"
            "mov r9, %[base]\n\t"
            "dsb\n\t"
            "isb\n\t"
            "blx %[init_func]\n\t"
            "mov r9, r4\n\t"
            :
            : [base] "r" ((u32)init_memory), [init_func] "r" (init_func)
            : "r0", "r1", "r2", "r3", "r4", "r12", "lr", "memory"
        );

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
