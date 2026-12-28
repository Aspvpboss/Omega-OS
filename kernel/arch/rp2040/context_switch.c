#include "kernel/process.h"

#define ICSR_REG      (*(volatile uint32_t *)0xE000ED04)
#define PENDSV_VALUE  (1u << 28) /* 0x10000000 */

extern volatile process_t *current_process;
extern volatile process_t *next_process;

/* Trigger PendSV to switch context */
void context_switch(void) {
    ICSR_REG = PENDSV_VALUE;
    __asm volatile ("dsb" ::: "memory");
    __asm volatile ("isb" ::: "memory");
}

/* Swap active process pointer (scheduler hook) */
void pendsv_switch_process(void) {
    current_process = next_process;
}

/* PendSV handler (naked to avoid compiler touching r4-r11 or MSP) */
__attribute__((naked)) void isr_pendsv(void) {
    __asm volatile (
        ".syntax unified            \n"
        ".thumb                     \n"

        /* Read PSP and make room for r4-r11 */
        "mrs   r0, psp              \n"
        "subs  r0, r0, #32          \n"

        /* Skip saving on first boot */
        "ldr   r1, =current_process \n"
        "ldr   r2, [r1]             \n"
        "cmp   r2, #0               \n"
        "beq   load_next            \n"

        /* Save PSP and r4-r11 */
        "str   r0, [r2, #0]         \n"
        "stmia r0!, {r4-r7}         \n"
        "mov   r4, r8               \n"
        "mov   r5, r9               \n"
        "mov   r6, r10              \n"
        "mov   r7, r11              \n"
        "stmia r0!, {r4-r7}         \n"

        /* Switch process pointer */
        "load_next:                 \n"
        "push  {lr}                 \n"
        "bl    pendsv_switch_process\n"
        "pop   {r0}                 \n"
        "mov   lr, r0               \n"

        /* Load next PSP */
        "ldr   r1, =current_process \n"
        "ldr   r2, [r1]             \n"
        "ldr   r0, [r2, #0]         \n"

        /* Restore r8-r11 */
        "adds  r0, r0, #16          \n"
        "ldmia r0!, {r4-r7}         \n"
        "mov   r8, r4               \n"
        "mov   r9, r5               \n"
        "mov   r10, r6              \n"
        "mov   r11, r7              \n"

        /* Restore r4-r7 and update PSP */
        "subs  r0, r0, #32          \n"
        "ldmia r0!, {r4-r7}         \n"
        "adds  r0, r0, #16          \n"
        "msr   psp, r0              \n"

        /* Return to Thread mode using PSP */
        "ldr   r0, =0xFFFFFFFD      \n"
        "mov   lr, r0               \n"
        "bx    lr                   \n"
    );
}
