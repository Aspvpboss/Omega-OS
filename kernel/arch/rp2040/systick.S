.global isr_systick
.global _init_systick

.thumb_func
_init_systick:
    push {r0, r1, r2}
    
    ldr r0, =REG_BASE
   
    // sets systick reg value to 0
    ldr r2, =SYST_CVR_OFFSET
    add r1, r0, r2 // calculate address to CVR reg using BASE + OFFSET
    mov r2, #0
    str r2, [r1, #0]
   
    // sets value for systick to reset to
    ldr r2, =SYST_RVR_OFFSET
    add r1, r0, r2 // calculate address to RVR reg using BASE + OFFSET
    ldr r2, =SYSTICK_RESET_VALUE
    str r2, [r1, #0]
   
    // configures and enables systick
    ldr r2, =SYST_CSR_OFFSET
    add r1, r0, r2 // calculate address to CSR reg using BASE + OFFSET
    mov r2, #0x3
    str r2, [r1, #0]

    pop {r0, r1, r2}
    bx lr


.thumb_func
isr_systick:
    push {r4, lr} 
    bl systick_handler
    pop {r4, pc} 


.equ REG_BASE, 0xe0000000
.equ SYST_CSR_OFFSET, 0xe010
.equ SYST_RVR_OFFSET, 0xe014
.equ SYST_CVR_OFFSET, 0xe018
.equ SYSTICK_RESET_VALUE, 0x3E8 // 0x3E8 is once per millisecond roughly, 1 is once a micro second
