#include "syscall.h"
#include "kernel_stdio.h"
#include <pico/stdlib.h>

u32 _syscall_handler(u32 kernel_routine, u32 arg0, u32 arg1) {
    
    omega_printf("routine: %d arg0: %d arg1: %d\n", kernel_routine, arg0, arg1);

    return 0;
}
