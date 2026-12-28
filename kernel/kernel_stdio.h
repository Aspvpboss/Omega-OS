#ifndef OMEGA_PUTCHAR_H
#define OMEGA_PUTCHAR_H

#include "shared/stdtypes.h"

u32 omega_putchar(u8 ch);
u32 omega_getchar();
void omega_printf(const char *fmt, ...);
u32 _init_stdio(void);

#endif
