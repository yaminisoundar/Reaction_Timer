#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <stdbool.h>

//joystick directions
typedef enum {
    JOYSTICK_NONE,   //no direction
    JOYSTICK_UP,     //up
    JOYSTICK_DOWN,   //down
    JOYSTICK_LEFT,   //left to quit
    JOYSTICK_RIGHT   //right to quit
} JoystickDirection;

//function declarations
bool Joystick_init(void);
void Joystick_cleanup(void);
JoystickDirection Joystick_getDirection(void);
void Joystick_waitForRelease(void);

#endif
