

.global isr_svcall
.thumb_func
isr_svcall:
    // copies EXC_RETURN to a reg
    mov r3, lr          
    movs r1, #4         // bit 2 bitmask for (SPSEL)
    tst r3, r1          // checks if bit 2 is set 
    beq use_msp         // if 0, use msp
    mrs r3, psp         
    b load_args

use_msp:
    mrs r3, msp         @ Grab MSP

load_args:
    ldr r0, [r3, #0] 
    ldr r1, [r3, #4] 
    ldr r2, [r3, #8] 

    push {r3, lr}
    bl _syscall_handler 
    pop {r3}
    str r0, [r3, #0]
    pop {pc}


