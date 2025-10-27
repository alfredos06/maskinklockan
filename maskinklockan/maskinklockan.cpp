#include <stdio.h>
#include "pico/stdlib.h"

struct ShiftRegisterPins {
    uint SRDATA_PIN;
    uint OUTPUT_ENABLE_PIN;
    uint RCLK_PIN;
    uint SRCLK_PIN;
    uint SRCLEAR_PIN;

    uint pins[5];
};

ShiftRegisterPins SR0 = {22, 21, 20, 19, 18, {22, 21, 20, 19, 18}};


const uint LED_PIN = 25;

// 1 = mitten
// 2 = höger ned
// 3 = ned
// 4 = höger upp
// 5 = vänster ned
// 6 = upp
// 7 = vänster upp


int sevSegNum[10][8] = {
     {0,0,1,1,1,1,1,1} // 0 Done
    ,{0,0,1,0,1,0,0,0} // 1 Done  
    ,{0,1,0,1,1,1,1,0} // 2 Done
    ,{0,1,1,1,0,0,1,0} // 3 Done
    ,{0,1,1,0,1,0,0,1} // 4 Done
    ,{0,1,1,1,0,0,1,1} // 5 Done
    ,{0,1,1,1,0,1,1,1} // 6 Done
    ,{0,0,1,0,1,0,1,0} // 7 Done
    ,{0,1,1,1,1,1,1,1} // 8 Done
    ,{0,1,1,1,1,0,1,1} // 9 Done
};

void WriteDataToSR(ShiftRegisterPins &SR, int data[10][8], int number) {


    gpio_put(SR.SRCLK_PIN, 0);
    gpio_put(SR.RCLK_PIN, 0);
    gpio_put(SR.SRCLK_PIN, 1);

    for (int i = 8; i >= 0; i--) {

        gpio_put(SR.SRCLK_PIN, 0);
            gpio_put(SR.SRDATA_PIN, data[number][i]);
        gpio_put(SR.SRCLK_PIN, 1);

    }
    gpio_put(SR.SRCLK_PIN, 0);
    gpio_put(SR.RCLK_PIN, 1);
    gpio_put(SR.SRCLK_PIN, 1);
}

void InitShiftRegister(ShiftRegisterPins &SR) {

     for (int i : SR.pins) {
        gpio_init(SR.pins[i]);
        gpio_set_dir(SR.pins[i], GPIO_OUT);
    }

}


int main()
{
    stdio_init_all();
    
    gpio_init(LED_PIN);
    
    gpio_set_dir(LED_PIN, GPIO_OUT);

    InitShiftRegister(SR0);

    gpio_put(SR0.SRCLEAR_PIN, 1);

    for (int i = 0; i < 9; i++) {
        WriteDataToSR(SR0, sevSegNum, i);
        sleep_ms(500);
    }

    //WriteDataToSR(SR0, sevSegNum, 1);

    gpio_put(SR0.OUTPUT_ENABLE_PIN, 0);

    while (true) {
        gpio_put(LED_PIN, 1);
        sleep_ms(1000);
        gpio_put(LED_PIN, 0);
        sleep_ms(1000);
    }
}
