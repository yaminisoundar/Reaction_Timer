#include "hal/joystick.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <stdint.h>

#define SPI_DEVICE "/dev/spidev0.0"
#define SPI_MODE SPI_MODE_0
#define SPI_BITS_PER_WORD 8
#define SPI_SPEED 1000000  //1 MHz

static bool isInitialized = false;
static int spi_fd = -1;
static int centerX = 2048, centerY = 2048;  //center values for 12 bit ADC
static const int THRESHOLD = 20;  //sensitivity threshold

static void sleepForMs(long long delayInMs) {
    usleep(delayInMs * 1000);  //convert miliseconds to microseconds
}

//reads from MCP3208 ADC channel (0-7)
static int readMCP3208Channel(int channel) {
    if (spi_fd < 0) return -1;

    uint8_t tx_buf[3] = {0};
    uint8_t rx_buf[3] = {0};

//MCP3208 command format
    tx_buf[0] = 0x06 | ((channel & 0x04) >> 2);  //start bit + single ended mode
    tx_buf[1] = (channel & 0x03) << 6;           //channel selection

    struct spi_ioc_transfer tr = {
        .tx_buf = (unsigned long)tx_buf,
        .rx_buf = (unsigned long)rx_buf,
        .len = 3,
        .delay_usecs = 0,
        .speed_hz = SPI_SPEED,
        .bits_per_word = SPI_BITS_PER_WORD,
    };

    if (ioctl(spi_fd, SPI_IOC_MESSAGE(1), &tr) < 0) {
        return -1;
    }

//extract 12-bit value from response
    int value = ((rx_buf[1] & 0x0F) << 8) | rx_buf[2];
    return value;
}

bool Joystick_init(void) {
    if (isInitialized) return true;

    spi_fd = open(SPI_DEVICE, O_RDWR);
    if (spi_fd < 0) return false;

//configure SPI
    int mode = SPI_MODE;
    int bits = SPI_BITS_PER_WORD;
    int speed = SPI_SPEED;

    ioctl(spi_fd, SPI_IOC_WR_MODE, &mode);
    ioctl(spi_fd, SPI_IOC_WR_BITS_PER_WORD, &bits);
    ioctl(spi_fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);

//reads  initial values for calibration
    int x = readMCP3208Channel(0);  //x axis to CH0
    int y = readMCP3208Channel(1);  //y axis to CH1

    if (x < 0 || y < 0) {
        close(spi_fd);
        return false;
    }

    centerX = x;
    centerY = y;
    isInitialized = true;
    return true;
}

void Joystick_cleanup(void) {
    if (isInitialized) {
        close(spi_fd);
        isInitialized = false;
    }
}

JoystickDirection Joystick_getDirection(void) {
    if (!isInitialized) return JOYSTICK_NONE;

    int x = readMCP3208Channel(0);
    int y = readMCP3208Channel(1);

    if (x < 0 || y < 0) return JOYSTICK_NONE;

    int deltaX = x - centerX;  //Difference from center
    int deltaY = y - centerY;

//checks if movement exceeds threshold
    if (abs(deltaX) > THRESHOLD || abs(deltaY) > THRESHOLD) {
        if (abs(deltaX) > abs(deltaY)) {
            return (deltaX > 0) ? JOYSTICK_RIGHT : JOYSTICK_LEFT;
        } else {
            return (deltaY > 0) ? JOYSTICK_UP : JOYSTICK_DOWN;
        }
    }

    return JOYSTICK_NONE;
}

void Joystick_waitForRelease(void) {
    while (Joystick_getDirection() != JOYSTICK_NONE) {
        sleepForMs(50);  //waits until joystick is released
    }
}
