#ifndef OMEGA_LOADER_H
#define OMEGA_LOADER_H

#include "shared/stdtypes.h"


typedef struct {
    u8 *src;
    u32 size;
    u32 entry_offset;
} elf_executable_t;


#endif
