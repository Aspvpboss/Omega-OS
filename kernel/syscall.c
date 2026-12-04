#include "syscall.h"
#include <stdio.h>

u32 _syscall_handler(u32 arg0, u32 arg1, u32 arg2) {
    
    printf("arg0: %d arg1: %d arg2: %d\n");

    return 0;
}
