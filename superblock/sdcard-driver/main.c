#include "sys.h"

int main(void) {
    while (1) {
        syscall(4, 5, 6);
        for (volatile uint32_t i = 0; i < 1000000; i++) { }   
    }

    return 0;
}
