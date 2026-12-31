#include "sys.h"
#include "omeg_stdio.h"
#include "omeg_stdlib.h"

int main(){
    while(1){
        omeg_printf("Hello fron init\n");
        omeg_sleepms(5000);
    }

    return 0;
}
