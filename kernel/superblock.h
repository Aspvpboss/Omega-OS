#ifndef SUPERBLOCK_H
#define SUPERBLOCK_H

#include "shared/stdtypes.h"

const u32 MAGIC_NUMBER = 0x47454d4F;

#define BOOT_NAME_LEN 16

typedef struct __attribute__((packed)) {
    u8  name[BOOT_NAME_LEN];
    u32 flash_addr;
    u32 size;
} boot_entry_t;

typedef struct __attribute__((packed)) {
    u32     magic;   // 0x47454D4F ("OMEG")
    u32     count;
    boot_entry_t entries[];
} boot_superblock_t;

#endif
