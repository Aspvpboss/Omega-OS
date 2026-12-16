#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "systick.h"
#include "superblock.h"
#include "block_allocator.h"
#include "putchar.h"
#include "shared/memmap_const.h"
#include "shared/omega_stdlib/include/sys.h"
#include <pico/stdio.h>

int kernel() {

    stdio_init_all();
    _init_systick();
    block_init_malloc();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    
    boot_superblock_t *sb = (boot_superblock_t*)__superblock_start;


    // printf("magic: %x - # entries: %d\n", sb->magic, sb->count);
    while(1){
        // u32 result = syscall(1, 67, 12);
        omega_putchar('a');
        omega_putchar('\n');
        // printf("%d: result %d\n", get_timer(), result);
        sleep_ms(200); 
    }

    return 0;
}
