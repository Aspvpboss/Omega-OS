.syntax unified
.cpu cortex-m0plus
.thumb

.global save_and_disable_irq
.thumb_func
disable_irq:
    mrs r0, primask     @ Read current PRIMASK into r0 (return value)
    cpsid i             @ Disable interrupts
    bx lr

.global restore_irq
.thumb_func
enable_irq:
    msr primask, r0     @ Write r0 back into PRIMASK
    bx lr
