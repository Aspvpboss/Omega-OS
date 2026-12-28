#include <string.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "systick.h"
#include "superblock.h"
#include "block_allocator.h"
#include "kernel_stdio.h"
#include "process.h"

#include "shared/memmap_const.h"
#include "shared/omega_stdlib/include/sys.h"


int kernel() {

    _init_stdio();
    _init_systick();
    block_init_malloc();

    // waits for me to enable
    omega_getchar();

    boot_superblock_t *sb = (boot_superblock_t *)__superblock_start;
    if (sb->magic != MAGIC_NUMBER) return 1;

    boot_entry_t entry;
    memcpy(&entry, &sb->entries[0], sizeof(entry));
    
    process_t process = {0};
    create_process((u32*)entry.flash_addr, entry.size, 1024, &process); 

    while (1)
        tight_loop_contents();

    return 0;
}
