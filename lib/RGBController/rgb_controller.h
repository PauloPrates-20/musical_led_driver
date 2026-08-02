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

struct HueValues {
    uint8_t r;
    uint8_t g;
    uint8_t b;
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
    void write();
    void setMode(ControllerModes mode);
    void setInterval(uint8_t interval_ms);
    void setBrightness(float brightness);
    float getBrightness();
    uint8_t getInterval();
    ControllerModes getMode();
    void loop();
    void reset();
    void setRedHue(uint8_t val);
    void setGreenHue(uint8_t val);
    void setBlueHue(uint8_t val);
    uint8_t getRedHue();
    uint8_t getGreenHue();
    uint8_t getBlueHue();

private:
    LED _r, _g, _b;
    LedCycles _cycle;
    ControllerModes _mode;
    uint8_t _interval;
    float _bright;
    HueValues _hue;
};

extern RGBController rgb;