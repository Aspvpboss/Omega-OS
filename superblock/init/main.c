#include "sys.h"
#include "omeg_stdio.h"

int main(){
    while(1){
        omeg_printf("Hello fron init\n");
        syscall(SYSCALL_SLEEP, 1000, 0);
    }

    return 0;
}
