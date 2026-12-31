#include "stdtypes.h"
#include "sys.h"
#include <stdarg.h>

#define BUF_SIZE 128
static u32 index = 0;
char str_buf[BUF_SIZE];
void omeg_putchar(int c) {
    if(index >= BUF_SIZE) return;
    str_buf[index] = c;
    index++;
}

static void print_uint(u32 val, u32 base, i32 uppercase) {
    char buf[16];
    const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    int i = 0;

    if (val == 0) {
        omeg_putchar('0');
        return;
    }
    while (val > 0) {
        buf[i++] = digits[val % base];
        val /= base;
    }
    while (i > 0) {
        omeg_putchar(buf[--i]);
    }
}

void omeg_printf(const char *fmt, ...) {
    index = 0;
    va_list args;

    va_start(args, fmt);

    for (const char *p = fmt; *p; p++) {
        if (*p != '%') {
            omeg_putchar(*p);
            continue;
        }
        switch (*++p) {
            case 'c':
                omeg_putchar((char)va_arg(args, i32));
                break;
            case 's': {
                const char *s = va_arg(args, const char *);
                if (!s) s = "(null)";
                while (*s) omeg_putchar(*s++);
                break;
            }
            case 'd':
            case 'i': {
                i32 v = va_arg(args, i32);
                if (v < 0) {
                    omeg_putchar('-');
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
                if (*p == 'p') { omeg_putchar('0'); omeg_putchar('x'); }
                print_uint((uintptr_t)va_arg(args, void *), 16, *p == 'X');
                break;
            case '%':
                omeg_putchar('%');
                break;
            default:
                omeg_putchar('%');
                omeg_putchar(*p);
                break;
        }
    }
    va_end(args);
    str_buf[index] = '\0';

    syscall(SYSCALL_PRINTF, (u32)str_buf, 0);
}
