#include <string.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "systick.h"
#include "superblock.h"
#include "block_allocator.h"
#include "kernel_stdio.h"
#include "shared/memmap_const.h"
#include "shared/omega_stdlib/include/sys.h"
#include <pico/platform/common.h>
#include <pico/stdio_usb.h>

int kernel() {

    _init_stdio();
    _init_systick();
    block_init_malloc();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
   
    while(!stdio_usb_connected()){
        tight_loop_contents();
    }

    boot_superblock_t *sb = (boot_superblock_t*)__superblock_start;
    if(sb->magic != MAGIC_NUMBER) return 1;

    for (u32 i = 0; i < sb->count; i++) {
        boot_entry_t entry;

        memcpy(&entry, &sb->entries[i], sizeof(entry));

        char name_buf[BOOT_NAME_LEN + 1];
        memcpy(name_buf, entry.name, BOOT_NAME_LEN);
        name_buf[BOOT_NAME_LEN] = '\0';

        omega_printf("%s\n", name_buf);
    }

    // printf("magic: %x - # entries: %d\n", sb->magic, sb->count);
    while(1){
        u32 result = syscall(1, 67, 12);
        // omega_printf("%d\n", result);
        omega_printf("Yo Gurt %d\n", result);
        sleep_ms(200); 
    }

    return 0;
}
