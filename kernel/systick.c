#include "systick.h"

volatile static usize timer;

void systick_handler() {
    timer++; 
}

usize get_timer(){
    return timer;
}


