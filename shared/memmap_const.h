#ifndef KERNEL_CONST_H
#define KERNEL_CONST_H

#include "stdtypes.h"

/* Flash */
extern u8 __flash_binary_start[];
extern u8 __boot2_start__[];
extern u8 __boot2_end__[];
extern u8 __logical_binary_start[];
extern u8 __flash_binary_end[];
extern u8 __superblock_start[];
extern u8 __superblock_end[];

/* Kernel RAM (.data & .bss) */
extern u8 __data_start__[];
extern u8 __data_end__[];
extern u8 __bss_start__[];
extern u8 __bss_end__[];

/* Unified Heap (User Processes & Dynamic Allocations) */
extern u8 __end__[];
extern u8 __HeapLimit[];

/* Core 0 Kernel Stack (MSP in SCRATCH_Y) */
extern u8 __StackTop[];
extern u8 __StackLimit[];

/* Core 1 Kernel Stack (MSP in SCRATCH_X) */
extern u8 __StackOneTop[];
extern u8 __StackOneBottom[];

/* Scratch X & Y Boundaries */
extern u8 __scratch_x_start__[];
extern u8 __scratch_x_end__[];
extern u8 __scratch_y_start__[];
extern u8 __scratch_y_end__[];


#endif
