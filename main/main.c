#include <stdio.h>
#include "scroll_wheel.h"
#include "ui.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

void app_main(void){

    input_manager_init();
    scroll_wheel_init();    
    ui_init();

}


