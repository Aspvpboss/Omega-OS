#include "sys.h"

int main(){
    while(1){
        syscall(1, 2, 3);
        for (volatile int i = 0; i < 1000000; i++) { }   
    }

    return 0;
}
