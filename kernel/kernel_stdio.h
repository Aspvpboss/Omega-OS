#ifndef OMEGA_PUTCHAR_H
#define OMEGA_PUTCHAR_H

#include "shared/stdtypes.h"

u32 omega_putchar(u32 ch);
void omega_printf(const char *fmt, ...);
u8 _init_stdio(void);

#endif
