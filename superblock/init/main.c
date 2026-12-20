#include "hardware/gpio.h"
#include "pico/multicore.h"
#include "shared/omega_stdlib/include/sys.h"

int main(){
    syscall(1, 12345678, 1);

    return 0;
}
