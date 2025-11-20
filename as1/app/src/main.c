#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include "hal/led.h"
#include "hal/joystick.h"

//gets current time in milliseconds
static long long getTimeInMs(void) {
    struct timespec spec;
    clock_gettime(CLOCK_REALTIME, &spec);
    return spec.tv_sec * 1000 + spec.tv_nsec / 1000000;
}

//sleeps for specified milliseconds
static void sleepForMs(long long delayInMs) {
    usleep(delayInMs * 1000);
}

//flashs leds 4x when it starts
static void flashReadySequence(void) {
    for (int i = 0; i < 4; i++) {
        Led_turnOn(LED_GREEN);
        sleepForMs(250);
        Led_turnOff(LED_GREEN);
        Led_turnOn(LED_RED);
        sleepForMs(250);
        Led_turnOff(LED_RED);
    }
}

//waits a random amount of time between 0.5s and 3.0s
static long long getRandomDelay(void) {
    return (rand() % 2500) + 500;
}

//flashs leds multiple times for correct/incorrect feedback
static void flashLedMultiple(LedColor color, int times) {
    long long interval = 1000 / (2 * times);  //calculate on/off intervals
    for (int i = 0; i < times; i++) {
        Led_turnOn(color);
        sleepForMs(interval);
        Led_turnOff(color);
        sleepForMs(interval);
    }
}

int main(void) {
    printf("Hello embedded world, from Yamini!\n\n");
    printf("When the LEDs light up, press the joystick in that direction!\n");
    printf("(Press left or right to exit)\n");

//initalizing leds
    if (!Led_init()) {
        printf("ERROR: Failed to initialize LEDs\n");
        return 1;
    }

//initializing joystick
    if (!Joystick_init()) {
        printf("ERROR: Failed to initialize joystick\n");
        Led_cleanup();
        return 1;
    }

    srand(time(NULL));  //seed random number generator
    long long bestTime = -1;  //tracks best reaction time
    bool gameRunning = true;

//main game loop
    while (gameRunning) {
        //prints "get ready" and flash leds
        printf("Get ready...\n");
        flashReadySequence();

        //checks if joystick is pressed
        if (Joystick_getDirection() == JOYSTICK_UP ||
            Joystick_getDirection() == JOYSTICK_DOWN) {
            printf("Please let go of joystick\n");
            Joystick_waitForRelease();
        }

        //random delay
        long long delay = getRandomDelay();
        sleepForMs(delay);

        //checks for early press
        if (Joystick_getDirection() == JOYSTICK_UP ||
            Joystick_getDirection() == JOYSTICK_DOWN) {
            printf("Too soon!\n");
            continue;  //goes back to step 1
        }

        //chooses random direction
        JoystickDirection targetDir = (rand() % 2 == 0) ? JOYSTICK_UP : JOYSTICK_DOWN;
        printf("Press %s now!\n", (targetDir == JOYSTICK_UP) ? "UP" : "DOWN");

        //lights appropriate LED
        if (targetDir == JOYSTICK_UP) {
            Led_turnOn(LED_GREEN);
        } else {
            Led_turnOn(LED_RED);
        }

        //times the response
        long long startTime = getTimeInMs();
        JoystickDirection userDir = JOYSTICK_NONE;
        long long reactionTime = 0;

        //waits for 5 seconds b4 quitting
        while (userDir == JOYSTICK_NONE && reactionTime < 5000) {
            userDir = Joystick_getDirection();
            reactionTime = getTimeInMs() - startTime;
            sleepForMs(10);  //small delay to prevent busy waiting
        }

        Led_turnOffAll(); //turns off led after response

        //processes the result
        if (reactionTime >= 5000) {
            printf("No input within 5000ms; quitting!\n");
            break;
        }

        if (userDir == JOYSTICK_LEFT || userDir == JOYSTICK_RIGHT) {
            printf("User selected to quit.\n");
            gameRunning = false;
        }
        else if (userDir == targetDir) {
            printf("Correct!\n");

            //checks for new best time
            if (bestTime == -1 || reactionTime < bestTime) {
                printf("New best time!\n");
                bestTime = reactionTime;
            }

            printf("Your reaction time was %lldms; best so far in game is %lldms.\n",
                   reactionTime, bestTime);
            flashLedMultiple(LED_GREEN, 5);  //flashes green for correct
        }
        else {
            printf("Incorrect.\n");
            flashLedMultiple(LED_RED, 5);  //flashes red for incorrect
        }
    }

    //cleans up the hardware
    Joystick_cleanup();
    Led_cleanup();
    return 0;
}
