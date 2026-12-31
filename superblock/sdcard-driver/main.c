#include "sys.h"
#include "omeg_stdio.h"
#include "omeg_stdlib.h"

int main(void) {
    while (1) {
        omeg_printf("Hello fron sdcard-driver\n");
        omeg_sleepms(1000);
    }

    return 0;
}
