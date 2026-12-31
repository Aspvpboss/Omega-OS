#include "kernel_stdio.h"
#include <stdarg.h>


PRIVATE void print_uint(u32 val, u32 base, i32 uppercase) {
    char buf[16];
    const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    int i = 0;

    if (val == 0) {
        omega_putchar('0');
        return;
    }
    while (val > 0) {
        buf[i++] = digits[val % base];
        val /= base;
    }
    while (i > 0) {
        omega_putchar(buf[--i]);
    }
}

PUBLIC void omega_printf(const char *fmt, ...) {
    va_list args;

    // print_uint((u32)fmt, 16, 1);
    // omega_putchar('\n');
    // return;
    va_start(args, fmt);

    for (const char *p = fmt; *p; p++) {
        if (*p != '%') {
            omega_putchar(*p);
            continue;
        }
        switch (*++p) {
            case 'c':
                omega_putchar((char)va_arg(args, i32));
                break;
            case 's': {
                const char *s = va_arg(args, const char *);
                if (!s) s = "(null)";
                while (*s) omega_putchar(*s++);
                break;
            }
            case 'd':
            case 'i': {
                i32 v = va_arg(args, i32);
                if (v < 0) {
                    omega_putchar('-');
                    print_uint((i32)(-(i64)v), 10, 0);
                } else {
                    print_uint((u32)v, 10, 0);
                }
                break;
            }
            case 'u':
                print_uint(va_arg(args, u32), 10, 0);
                break;
            case 'x':
                print_uint(va_arg(args, u32), 16, 0);
                break;
            case 'X':
            case 'p':
                if (*p == 'p') { omega_putchar('0'); omega_putchar('x'); }
                print_uint((uintptr_t)va_arg(args, void *), 16, *p == 'X');
                break;
            case '%':
                omega_putchar('%');
                break;
            default:
                omega_putchar('%');
                omega_putchar(*p);
                break;
        }
    }
    va_end(args);
}
