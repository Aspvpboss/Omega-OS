#include "syscall.h"
#include <stdio.h>

u32 _syscall_handler(u32 arg0, u32 arg1, u32 arg2) {
    
    printf("arg0: %x arg1: %x arg2: %x\n");

    return 0;
}
