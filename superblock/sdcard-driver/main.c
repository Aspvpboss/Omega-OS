#include "sys.h"
#include "omeg_stdio.h"

int main(void) {
    while (1) {
        omeg_printf("Hello fron sdcard-driver\n");
        for (volatile uint32_t i = 0; i < 1000000; i++) { }   
    }

    return 0;
}
