.syntax unified


.global context_switch
.global isr_pendsv

.extern stack_pointer
.thumb_func

context_switch:
    push {r0, r1, lr} 
    ldr r0, =ICSR_REG
    ldr r1, =PENDSV_VALUE
    str r1, [r0, #0]
    isb
    pop {r0, r1, pc} 


isr_pendsv:
    ldr   r0, =stack_pointer
    msr   psp, r0          

    mrs   r0, control
    movs  r1, #2           
    orrs  r0, r1
    msr   control, r0
    isb                   
    pop {r0}
    bx r0




.equ PENDSV_VALUE, 0x10000000
.equ ICSR_REG, 0xe000ed04
