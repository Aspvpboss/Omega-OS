#ifndef PICO_SUPERBLOCK_H
#define PICO_SUPERBLOCK_H

#include "shared/stdtypes.h"

const u32 MAGIC_NUMBER = 0x47454d4F;

typedef struct __attribute__((packed)) {
    u8     name[16];
    u32 flash_addr;
    u32 size;
} boot_entry_t;

typedef struct __attribute__((packed)) {
    u32     magic;   // 0x47454D4F ("OMEG")
    u32     count;
    boot_entry_t entries[];
} boot_superblock_t;

#endif
