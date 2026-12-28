#include "shared/omega_stdlib/include/sys.h"

int main(){
    while(1){
        __asm__ volatile (
            "svc #0"
        );
        for (volatile uint32_t i = 0; i < 1000000; i++) { }   
    }

    return 0;
}
