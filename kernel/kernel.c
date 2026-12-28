#include <pico/time.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "systick.h"
#include "superblock.h"
#include "block_allocator.h"
#include "kernel_stdio.h"
#include "scheduler.h"

#include "shared/memmap_const.h"
#include "shared/omega_stdlib/include/sys.h"


int kernel() {

    _init_stdio();
    init_process_table();
    init_scheduler();
    block_init_malloc();

    // waits for me to enable
    omega_getchar();

    boot_superblock_t *sb = (boot_superblock_t *)__superblock_start;
    if (sb->magic != MAGIC_NUMBER) return 1;
    
    boot_entry_t entry;
    memcpy(&entry, &sb->entries[0], sizeof(entry));
    
    create_process((u32*)entry.flash_addr, entry.size, 1024); 
    memcpy(&entry, &sb->entries[1], sizeof(entry));
    
    create_process((u32*)entry.flash_addr, entry.size, 1024); 
    print_process_table(); 
    sleep_ms(1000);
    
    _init_systick();

    while (1){
        print_process_table();
        omega_printf("%u %u\n", next_process->quantum_remaining, current_process->quantum_remaining);
        sleep_ms(500);
    }

    return 0;
}
