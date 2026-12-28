#include "shared/omega_stdlib/include/sys.h"

int main(void) {
    while (1) {
        __asm__ volatile (
            "movs r0, #7 \n"
            "movs r1, #4 \n"
            "movs r2, #5 \n"
            "svc  #0     \n"
            ::: "r0", "r1", "r2", "memory"
        );
        for (volatile uint32_t i = 0; i < 1000000; i++) { }   
    }

    return 0;
}
