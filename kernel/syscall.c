#include "syscall.h"
#include "shared/omega_stdlib/include/sys.h"
#include "kernel_stdio.h"

PUBLIC u32 _syscall_handler(u32 kernel_routine, u32 arg0, u32 arg1) {
    switch(kernel_routine) {
        
        case SYSCALL_PRINTF: {
            omega_printf("%s", (const u8 *)arg0);
            break;
        }

        default:
            return 1;
    }

    return 0;
}
