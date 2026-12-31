#include <pico/time.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "systick.h"
#include "superblock.h"
#include "block_allocator.h"
#include "kernel_stdio.h"
#include "scheduler.h"
#include "interupts.h"

#include "shared/memmap_const.h"
#include "shared/omega_stdlib/include/sys.h"


PUBLIC int kernel() {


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
    
    if(create_process((u32*)entry.flash_addr, entry.size, 1024))
        omega_printf("init failed to init\n");
    memcpy(&entry, &sb->entries[1], sizeof(entry));
    
    if(create_process((u32*)entry.flash_addr, entry.size, 1024)) 
        omega_printf("sdcard-driver failed to init\n");
    print_process_table(); 

    disable_irq(); 
    _init_systick();
    enable_irq();


    while (1){
        tight_loop_contents();
    }

    return 0;
}
