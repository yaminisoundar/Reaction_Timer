#include "hal/led.h"
#include <stdio.h>
#include <stdbool.h>

//led file paths for the board
#define GREEN_LED_PATH "/sys/class/leds/ACT/brightness"
#define RED_LED_PATH "/sys/class/leds/PWR/brightness"

static bool isInitialized = false;

bool Led_init(void) {
    if (isInitialized) return true;
    Led_turnOffAll();  //start with leds off
    isInitialized = true;
    return true;
}

void Led_cleanup(void) {
    Led_turnOffAll();  //turn off leds when program exits
    isInitialized = false;
}

void Led_turnOn(LedColor color) {
    const char* path = (color == LED_GREEN) ? GREEN_LED_PATH : RED_LED_PATH;
    FILE* file = fopen(path, "w");
    if (file) {
        fprintf(file, "1");  //1 to turn led on
        fclose(file);
    }
}

void Led_turnOff(LedColor color) {
    const char* path = (color == LED_GREEN) ? GREEN_LED_PATH : RED_LED_PATH;
    FILE* file = fopen(path, "w");
    if (file) {
        fprintf(file, "0");  //0 to turn led off
        fclose(file);
    }
}

void Led_turnOffAll(void) {
    Led_turnOff(LED_GREEN);
    Led_turnOff(LED_RED);
}
