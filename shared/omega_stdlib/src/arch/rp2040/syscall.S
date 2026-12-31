.syntax unified
.thumb
.global syscall
.thumb_func
syscall:
    svc #0
    bx  lr
