#pragma once

#include <stdint.h>
#include "led.h"

enum LedCycles {
    RED,
    GREEN,
    BLUE,
    CYCLES
};

enum ControllerModes {
    MODE_IDLE,
    MODE_RED,
    MODE_GREEN,
    MODE_BLUE,
    MODE_WHITE,
    MODE_RGB,
    MODE_MUSIC,
    MODE_OFF,
    MODE_COUNT,
};

class RGBController {
public:
    RGBController(uint8_t r_pin, uint8_t g_pin, uint8_t b_pin);
    void idle();
    void on();
    void off();
    void red();
    void green();
    void blue();
    void write(uint8_t r, uint8_t g, uint8_t b);
    void setMode(ControllerModes mode);
    void setInterval(uint64_t interval_ms);
    void setBrightness(uint8_t brightness);
    uint8_t getBrightness();
    uint64_t getInterval();
    ControllerModes getMode();
    void loop();
    void reset();

private:
    LED _r, _g, _b;
    LedCycles _cycle;
    ControllerModes _mode;
    uint64_t _interval;
    uint8_t _bright;
};

extern RGBController rgb;