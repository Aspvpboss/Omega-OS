#include "hardware/gpio.h"
#include "pico/multicore.h"

// this is 4kb not 1kb silly
int buf[1024] = {0};

int main(){

    gpio_put(PICO_DEFAULT_LED_PIN, 0);

    mutex_t mutex;
    mutex_init(&mutex); 

    buf[0] = 1;
    return 0;
}
