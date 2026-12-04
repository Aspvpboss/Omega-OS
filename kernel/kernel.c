#include <pico/stdio_usb.h>
#include <stdio.h>
#include <pico/stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "systick.h"
#include "superblock.h"
#include "block_allocator.h"
#include "shared/memmap_const.h"
#include "shared/omega_stdlib/include/sys.h"

int kernel() {
    
    _init_systick();
    block_init_malloc();
    stdio_init_all();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    
    boot_superblock_t *sb = (boot_superblock_t*)__superblock_start;

    while(!stdio_usb_connected()){

    }

    printf("magic: %x - # entries: %d\n", sb->magic, sb->count);

    while(1){
        
        u32 result = syscall(1, 67, 12);
        printf("%d: result %d\n", get_timer(), result);
        sleep_ms(200); 
    }

    return 0;
}
