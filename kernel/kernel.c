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


    }
    while (1)
        tight_loop_contents();

    return 0;
}
