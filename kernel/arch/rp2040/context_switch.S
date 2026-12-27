.syntax unified
.thumb

.global context_switch
.global isr_pendsv

.extern stack_pointer

.equ PENDSV_VALUE, 0x10000000
.equ ICSR_REG,     0xe000ed04
.equ EXC_RETURN_PSP, 0xFFFFFFFD // magic number

.thumb_func
context_switch:
    push {r0, r1, lr}
    ldr  r0, =ICSR_REG
    ldr  r1, =PENDSV_VALUE
    str  r1, [r0, #0]
    dsb
    isb
    pop  {r0, r1, pc}

.thumb_func
isr_pendsv:
    ldr  r0, =stack_pointer // loads process stack pointer addr into r0
    ldr  r0, [r0, #0] // deref the value into r0

    msr  psp, r0 // puts process SP into PSP

    ldr  r0, =EXC_RETURN_PSP
    mov  lr, r0
    bx   lr
