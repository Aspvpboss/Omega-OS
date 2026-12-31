#ifndef OMEGA_LOADER_H
#define OMEGA_LOADER_H

#include "shared/stdtypes.h"


typedef struct {
    const u8 *elf_file;
    u32 file_size;
    const u8 *src;
    u32 filesz;
    u32 memsz;
    u32 vaddr;
    u32 entry_offset;
} elf_executable_t;

u32 parse_elf_into_exe(const u8 *elf_file, u32 file_size, elf_executable_t *elf_exe);
u32 load_elf_into_memory(const elf_executable_t *elf_exe, void *dest);

#endif
