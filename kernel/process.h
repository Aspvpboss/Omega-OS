#ifndef OMEGA_PROCESS_H
#define OMEGA_PROCESS_H

#include "shared/stdtypes.h"

typedef struct {
    u32 *stack_pointer;
} process_t;




extern volatile process_t *current_process;
extern volatile process_t *next_process;


#endif
