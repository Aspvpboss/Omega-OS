#include "sys.h"
#include "omeg_stdio.h"

int main(){
    while(1){
        omeg_printf("Hello fron init\n");
        for (volatile int i = 0; i < 1000000; i++) { }   
    }

    return 0;
}
