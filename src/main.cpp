#include <iostream>
#include <cmath>
#include <stdio.h>
#include <vector>
#include <random>
#include <math.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_lcd_panel_ops.h"     // Základní operace s obrazovkou
#include "esp_lcd_panel_rgb.h"     // Specifické pro RGB/VGA (LCD_CAM periferie)
#include "driver/gpio.h"           // Nastavení pinů
#include "esp_heap_caps.h"        // Správa paměti (pro PSRAM)
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_rgb.h"

#define monitorHeight 480
#define monitorWidth 640



void nastavocacIO(std::pmr::vector<gpio_num_t> outputIO, std::pmr::vector<gpio_num_t> inputy) {
    gpio_config_t output_conf = {};
    output_conf.intr_type = GPIO_INTR_DISABLE;
    output_conf.mode = GPIO_MODE_OUTPUT;
    for (auto outoo : outputIO) {
        output_conf.pin_bit_mask |= 1ULL << outoo;
    }
    output_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    output_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&output_conf);
    gpio_config_t inputs_conf = {};
    inputs_conf.intr_type = GPIO_INTR_DISABLE;
    inputs_conf.mode = GPIO_MODE_INPUT;
    for (auto intup : inputy) {
        output_conf.pin_bit_mask |= 1ULL << intup;
    }
    inputs_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    inputs_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&inputs_conf);
}



uint8_t* nastavovac(const int pinyRGB[], const int pinySync[]) {
    esp_lcd_panel_handle_t panel_handlerer = NULL;

    esp_lcd_rgb_panel_config_t nastaveni = {
        .clk_src = LCD_CLK_SRC_DEFAULT,
        .timings = {
            .pclk_hz = 25000000,
            .h_res = monitorWidth,
            .v_res = monitorHeight,
            .hsync_pulse_width = 96,
            .hsync_back_porch = 48,
            .hsync_front_porch = 16,
            .vsync_pulse_width = 2,
            .vsync_back_porch = 33,
            .vsync_front_porch = 10,
            .flags = {
                .hsync_idle_low = false,
                .vsync_idle_low = false,
            },
        },
        .data_width = 8,
        .bits_per_pixel = 8,
        .num_fbs = 1,
        .sram_trans_align = 64,
        .psram_trans_align = 64,
        .hsync_gpio_num = pinySync[0],
        .vsync_gpio_num = pinySync[1],
        .pclk_gpio_num = 15,
        .disp_gpio_num = -1,
        .data_gpio_nums = {
            pinyRGB[0], pinyRGB[1], pinyRGB[2], pinyRGB[3], pinyRGB[4], pinyRGB[5],
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
        },
        .flags = {
            .fb_in_psram = false,
        },
    };

    esp_lcd_new_rgb_panel(&nastaveni, &panel_handlerer);
    esp_lcd_panel_reset(panel_handlerer);
    esp_lcd_panel_init(panel_handlerer);

    uint8_t *framebuffer;
    esp_lcd_rgb_panel_get_frame_buffer(panel_handlerer, 1, (void**)&framebuffer);
    esp_lcd_panel_draw_bitmap(panel_handlerer, 0, 0, monitorWidth, monitorHeight, framebuffer);
    return framebuffer;
}

void drawRectanglein(uint8_t barva, uint8_t *framebuffer, const int pos1[],const int pos2[]) {
    if (pos1[0] >= 0 and pos1[0] < monitorWidth and pos2[0] >= 0 and pos2[0] < monitorWidth and pos1[1] >= 0 and pos1[1] < monitorHeight and pos2[1] >= 0 and pos2[1] < monitorHeight){
        for (int y=pos1[1];y<=pos2[1];y+=1){
            for (int x=pos1[0];x<=pos2[0];x+=1){
                framebuffer[(y*monitorWidth)+x] = barva;
            }
        }
    }
}

void drawRectangle(int red, int green, int blue, uint8_t *framebuffer,int x1,int x2,int y1,int y2) {
    const int barva[] = {red, green, blue};
    uint8_t barvinek = 0;
    for (int i = 0; i < 3; i+=1) {
        uint8_t dvaBity = 0;
        if (barva[i] < 60) {
            dvaBity = 0b00;
        }
        if (barva[i] > 60) {
            dvaBity = 0b01;
        }
        if (barva[i] > 130) {
            dvaBity = 0b10;
        }
        if (barva[i] > 200) {
            dvaBity = 0b11;
        }
        barvinek |= (dvaBity << (2 * (2 - i)));
    }
    const int pos1[] = {x1, y1};
    const int pos2[] = {x2, y2};
    drawRectanglein(barvinek, framebuffer, pos1, pos2);
}

void cleanScreen(uint8_t *buffer) {
    drawRectangle(0,0,0,buffer,0,monitorWidth-1,0,monitorHeight-1);
}

bool aabbColision(std::vector<float> posA, std::vector<float> sizeA, std::vector<float> posB, std::vector<float> sizeB) {
    if (posA[0] <= posB[0] and posA[0] + sizeA[0] >= posB[0]) {
        if (posA[1] <= posB[1] and posA[1] + sizeA[1] >= posB[1]) {
            return true;
        }
        else if (posA[1] <= posB[1] + sizeB[1] and posA[1] + sizeA[1] >= posB[1] + sizeB[1]) {
            return true;
        }
    }
    else if (posA[0] <= posB[0] + sizeB[0] and posA[0] + sizeA[0] >= posB[0] + sizeB[0]) {
        if (posA[1] <= posB[1] and posA[1] + sizeA[1] >= posB[1]) {
            return true;
        }
        else if (posA[1] <= posB[1] + sizeB[1] and posA[1] + sizeA[1] >= posB[1] + sizeB[1]) {
            return true;
        }
    }
    else {
        return false;
    }
}

float absoluteValueFloat(float number) {
    if (number < 0) {
        number *= -1;
    }
    return number;
}

float absDistance(std::vector<float> objA, td::vector<float> objB) {

}

float to_powerOf(float number, int power) {
    for (int i=0;i<power;i+=1) {
        number *= number;
    }
}

int absoluteValueInt(int number) {
    int newnumber = number;
    if (newnumber < 0) {
        newnumber *= -1;
    }
    return newnumber;
}

struct ctverec {
    std::vector<float> pos1;
    std::vector<float> size;
    int x1 = 0;
    int x2 = 0;
    int y1 = 0;
    int y2 = 0;
    int red = 0;
    int blue = 0;
    int green = 0;
    int sizeX = 0;
    int sizeY = 0;
    float outerRad = 0;
    std::vector<float> centre;
    std::vector<float> jehorychlost;
    std::vector<int> color;
    ctverec(std::vector<float> pos, std::vector<float> size, std::vector<int> colorRGB, std::vector<float> rychlost){
        this->red = colorRGB[0];
        this->green = colorRGB[1];
        this->blue = colorRGB[2];
        this->pos1 = pos;
        this->size = size;
        this->jehorychlost = rychlost;
        this->x1 = int(this->pos1[0]);
        this->x2 = int(this->size[0]+this->pos1[0]);
        this->y1 = int(this->pos1[1]);
        this->y2 = int(this->size[1]+this->pos1[1]);
        this->sizeX = int(this->size[0]);
        this->sizeY = int(this->size[1]);
        this->centre = {pos1[0] + size[0] / 2, pos1[1] + size[1] / 2};
        this->outerRad = sqrt(to_powerOf(size[0], 2) + to_powerOf(size[1], 2));
    }
    void updatelocals() {
        x1 = int(pos1[0]);
        x2 = int(size[0]+pos1[0]);
        y1 = int(pos1[1]);
        y2 = int(size[1]+pos1[1]);
        sizeX = int(size[0]);
        sizeY = int(size[1]);
    }
    void smazCtverec(uint8_t *framebuffer) {
        drawRectangle(0,0,0,framebuffer,x1,x2,y1,y2);
    }
    void vykresliCtverec(uint8_t *framebuffer) {
        drawRectangle(red,green,blue,framebuffer,x1,x2,y1,y2);
    }
    void posunCtverec(std::vector<float> changeOver, uint8_t *framebuffer) {
        smazCtverec(framebuffer);
        pos1[0] += changeOver[0];
        pos1[1] += changeOver[1];
        updatelocals();
        vykresliCtverec(framebuffer);
    }
    void skakacka(uint8_t *framebuffer, std::vector<ctverec> kosticky) {

        if (pos1[0] < 0) {
            jehorychlost[0] *= -1;
            pos1[0] = 0;
            updatelocals();
        }
        if (pos1[0] >= monitorWidth-sizeX) {
            jehorychlost[0] *= -1;
            pos1[0] = monitorWidth-sizeX-1;
            updatelocals();
        }
        if (pos1[1] < 0) {
            jehorychlost[1] *= -1;
            pos1[1] = 0;
            updatelocals();
        }
        if (pos1[1] >= monitorHeight-sizeY) {
            jehorychlost[1] *= -1;
            pos1[1] = monitorHeight-sizeY-1;
            updatelocals();
        }
        posunCtverec(jehorychlost,framebuffer);  
    }
};

void cyclethroughMode(int &myMode, int limitMode) {
    if (myMode<limitMode) {
        myMode += 1;
    }
    else {
        myMode = 0;
    }
}

//inputy [0] = tlacitko na zmenu modu, [1] [2] = ovladani pingpongu
void mainloop(std::pmr::vector<gpio_num_t> inputs, std::vector<ctverec> &squares, int &lastMode, int &mainMode, uint8_t *framebuffer) {
    if ( ! (lastMode == gpio_get_level(inputs[0]))) {
        lastMode = gpio_get_level(inputs[0]);
        cyclethroughMode(mainMode, 1);
        cleanScreen(framebuffer);
    }
    if (mainMode==0) {
        for (ctverec &jedenctvr: squares) {
            jedenctvr.skakacka(framebuffer);
        }
    }
    if (mainMode==1) {

    }
}

float getRandomFloat(int min, int max) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(0.0f, 1.0f);
    float returnableValue = float((dis(gen)*(max-min+1))+min);
    return returnableValue;
}

std::vector<ctverec> generateCtverce(int numOfObj){
    std::vector<ctverec> returnlist = {};
    for (int i =0; i<numOfObj; i+=1) {
        returnlist.push_back(ctverec({getRandomFloat(0,monitorWidth-200),getRandomFloat(0,monitorHeight-200)},{getRandomFloat(0,100)
            ,getRandomFloat(0,100)}, {int(getRandomFloat(0,255)),int(getRandomFloat(0,255)),int(getRandomFloat(0,255))},
            {getRandomFloat(1,2),getRandomFloat(1,2)}));
    }
    return returnlist;
}

const int inputs[] = {1,38,37};
const int RGBpins[] = {4,5,15,7,18,17};
const int Syncpins[] = {42,41};

extern "C" void app_main(){
    uint8_t *framebuferFront = nastavovac(RGBpins,Syncpins);

    if (framebuferFront == NULL) {
        printf("doslo k chybe nedostatek pameti");
        return;
    }
    std::vector<ctverec> naseCtverce = generateCtverce(7);

    while(true) {
        vTaskDelay(pdMS_TO_TICKS(32));
        for (ctverec &jedenctvr: naseCtverce) {
            jedenctvr.skakacka(framebuferFront);
        }
    }
    return;
}