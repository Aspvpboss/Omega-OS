
.global _init_putchar
.global omega_putchar


.thumb_func
_init_stdio:
    push {lr}
    bl stdio_init_all
    pop {pc}

.thumb_func
omega_putchar:
    push {lr}
    mov r1, r0
    bl putchar
    pop {pc}
