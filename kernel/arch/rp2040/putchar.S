.global omega_putchar
.thumb_func
omega_putchar:
    push {lr}
    bl putchar
    pop {pc}
