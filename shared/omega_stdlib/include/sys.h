#ifndef OMEGA_SYS_H
#define OMEGA_SYS_H

#include "stdtypes.h"

typedef enum {
    SYSCALL_PRINTF,
    SYSCALL_YIELD,
    SYSCALL_SLEEP,
} syscall_routine;

u32 syscall(u32 kernel_routine, u32 arg0, u32 arg1);

#endif
