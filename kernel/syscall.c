#include "syscall.h"
#include "kernel/process.h"
#include "scheduler.h"
#include "shared/omega_stdlib/include/sys.h"
#include "kernel_stdio.h"

PUBLIC u32 _syscall_handler(u32 kernel_routine, u32 arg0, u32 arg1) {
    (void)arg1;

    switch (kernel_routine) {
        case SYSCALL_PRINTF: {
            omega_printf("%s", (const char *)arg0);
            break;
        }
        case SYSCALL_YIELD: {
            if (!current_process) return 1;
            current_process->state = PROCESS_READY;
            current_process->quantum_remaining = current_process->quantum_capacity;
            schedule_process();
            break;
        }
        case SYSCALL_SLEEP: {
            if (!current_process) return 1;
            if (arg0 == 0) {
                current_process->state = PROCESS_READY;
                current_process->quantum_remaining = current_process->quantum_capacity;
            } else {
                current_process->sleep_remaining = arg0;
                current_process->state = PROCESS_SLEEPING;
            }
            schedule_process();
            break;
        }
        default:
            return 1;
    }

    return 0;
}
