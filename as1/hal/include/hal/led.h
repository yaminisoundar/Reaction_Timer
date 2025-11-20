#ifndef LED_H
#define LED_H

#include <stdbool.h>

// led colors for the board
typedef enum {
    LED_GREEN,//for up
    LED_RED   //for down
} LedColor;

//function declarations
bool Led_init(void);
void Led_cleanup(void);
void Led_turnOn(LedColor color);
void Led_turnOff(LedColor color);
void Led_turnOffAll(void);

#endif
