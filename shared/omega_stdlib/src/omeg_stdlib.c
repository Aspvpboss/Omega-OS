#include "omeg_stdlib.h"

#include "sys.h"

u32 omeg_yield(){
    return syscall(SYSCALL_YIELD, 0, 0);
}

u32 omeg_sleepms(u32 ms) {
    return syscall(SYSCALL_SLEEP, ms, 0);
}
