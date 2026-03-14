#include <iostream>
#include <stdio.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_lcd_panel_ops.h"     // Základní operace s obrazovkou
#include "esp_lcd_panel_rgb.h"     // Specifické pro RGB/VGA (LCD_CAM periferie)
#include "driver/gpio.h"           // Nastavení pinů
#include "esp_heap_caps.h"        // Správa paměti (pro PSRAM)
#include "esp_log.h"
#include "driver/gpio.h"

extern "C" void app_main() {
    gpio_config_t io_conf = {};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pin_bit_mask = (1ULL << GPIO_NUM_7);
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&io_conf);

    // Nastavíme 1
    gpio_set_level(GPIO_NUM_7, 1);

    // Nekonečná smyčka, aby program neskončil
    while(1) {
        vTaskDelay(pdMS_TO_TICKS(1000)); // "Spinkej" 1 vteřinu a znova
    }
}


int main() {

    return 0;
}