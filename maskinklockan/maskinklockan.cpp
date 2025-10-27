#include <stdio.h>
#include "pico/stdlib.h"

/*
const enum class SR0Pins {
    SERIAL_PIN = 22,
    SR0_OUTPUT_ENABLE_PIN = 21,
    SR0_RCLK_PIN = 20,
    SR0_SRCLK_PIN = 19,
    SR0_SRCLEAR_PIN = 18
};
*/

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
    ,{0,1,1,0,0,1,1,0} // 4
    ,{0,0,1,1,0,1,1,0} // 5
    ,{0,0,1,1,1,0,1,0} // 6
    ,{0,1,1,0,0,0,0,0} // 7
    ,{0,1,1,1,1,1,1,0} // 8
    ,{0,1,1,1,0,1,1,0} // 9
};


const uint Data[8] = {0,1,1,1,1,1,1,1};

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

    //gpio_put(SRCLEAR_PIN, 1);

    WriteDataToSR(SR0, sevSegNum, 1);

    //gpio_put(OUTPUT_ENABLE_PIN, 0);

    while (true) {
        gpio_put(LED_PIN, 1);
        sleep_ms(1000);
        gpio_put(LED_PIN, 0);
        sleep_ms(1000);
    }
}
