.global isr_svcall
.thumb_func
isr_svcall:
    push {r4, lr}

    // copies EXC_RETURN to a reg
    mov r0, lr          
    movs r1, #4         // bit 2 bitmask for (SPSEL)
    tst r0, r1          // checks if bit 2 is set 
    beq use_msp         // if 0, use msp
    mrs r4, psp         
    b load_args

use_msp:
    mrs r4, msp         @ Grab MSP
    add r4, #8         

load_args:
    ldr r0, [r4, #0] 
    ldr r1, [r4, #4] 
    ldr r2, [r4, #8] 
//    ldr r3, [r4, #8]

    bl _syscall_handler 
    str r0, [r4, #0]
    pop {r4, pc}

