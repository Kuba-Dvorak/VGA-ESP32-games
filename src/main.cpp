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

int main() {
    auto lang = "C++";
    std::cout << "Hello and welcome to " << lang << "!\n";

    for (int i = 1; i <= 5; i++) {
        std::cout << "i = " << i << std::endl;
    }
    return 0;
}