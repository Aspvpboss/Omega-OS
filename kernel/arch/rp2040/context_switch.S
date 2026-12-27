.syntax unified
.thumb

.global context_switch
.global isr_pendsv

.extern current_process
.extern next_process

.equ PENDSV_VALUE,   0x10000000
.equ ICSR_REG,       0xE000ED04
.equ EXC_RETURN_PSP, 0xFFFFFFFD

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
    // grab the outgoing task's PSP
    mrs  r0, psp

    // makes room for r4-r11 (8 regs * 4 bytes = 32 bytes) 
    subs r0, r0, #32

    // saves r0 as the outgoing task's updated TCB->psp (offset 0) 
    ldr  r1, =current_process
    ldr  r2, [r1]             // r2 = current_tcb pointer
    cmp  r2, #0               // skip if very first task
    beq  load_next
    str  r0, [r2, #0]         // current_tcb->psp = r0

    // saves r4-r7 at the lowest 16 bytes of the 32-byte block
    stmia r0!, {r4-r7}

    // stages r8-r11 through r4-r7 and save at the upper 16 bytes
    mov  r4, r8
    mov  r5, r9
    mov  r6, r10
    mov  r7, r11
    stmia r0!, {r4-r7}

load_next:
    /* 6. Update current_tcb = next_tcb */
    ldr  r1, =current_process
    ldr  r2, =next_process
    ldr  r3, [r2]             // r3 = next_process pointer
    str  r3, [r1]             // current_process = next_process 


    ldr  r0, [r3, #0]         // r0 = next_process->stack_pointer 

    // restores r8-r11 from the upper 16 bytes
    adds r0, r0, #16
    ldmia r0!, {r4-r7}        // advances r0 to hardware frame
    mov  r8, r4
    mov  r9, r5
    mov  r10, r6
    mov  r11, r7

    /* 9. Move back to restore r4-r7 from the lower 16 bytes */
    subs r0, r0, #32
    ldmia r0!, {r4-r7}        /* r0 advances to offset +16 */

    // advance r0 past r8-r11 so it points to hardware frame (r0-r3, r12, lr, pc, xPSR)c:w
    adds r0, r0, #16

    // writes incoming stack pointer to psp
    msr  psp, r0

    // return to thread mode
    ldr  r0, =EXC_RETURN_PSP
    mov  lr, r0
    bx   lr
