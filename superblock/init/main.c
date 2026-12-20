#include "shared/omega_stdlib/include/sys.h"

int main(){
    while(1){
        __asm__ volatile (
            "svc #0"
        );
        break;
    }

    return 0;
}
