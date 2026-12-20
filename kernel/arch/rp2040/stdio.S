
.global _init_stdio
.global omega_putchar
.global omega_getchar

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

.thumb_func
omega_getchar:
    push {lr}
    bl getchar
    pop {pc}
