#include "hardware/gpio.h"

int buf[1024] = {0};

int main(){

    gpio_put(PICO_DEFAULT_LED_PIN, 0);

    buf[0] = 1;
    return 0;
}
