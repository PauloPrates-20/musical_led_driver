#pragma once

#include <stdint.h>
#include "led.h"
#include "../../include/config.h"

#define MIN_INTERVAL (uint8_t)10
#define MAX_INTERVAL (uint8_t)250

struct HueValues {
    uint8_t r = 255;
    uint8_t g = 255;
    uint8_t b = 255;

    HueValues() = default;
    HueValues(uint8_t _r, uint8_t _g, uint8_t _b) : r(_r), g(_g), b(_b) {}
};

class RGBController {
public:
    RGBController(uint8_t r_pin, uint8_t g_pin, uint8_t b_pin);
    void begin();
    void idle();
    void on();
    void off();
    void red();
    void green();
    void blue();
    void rgb();
    void write();
    void setMode(ControllerModes mode);
    void setInterval(uint8_t interval_ms);
    void setBrightness(float brightness);
    float getBrightness();
    uint8_t getInterval();
    ControllerModes getMode();
    virtual void dispatch();
    virtual void loop();
    void reset();
    void setRedHue(uint8_t val);
    void setGreenHue(uint8_t val);
    void setBlueHue(uint8_t val);
    uint8_t getRedHue();
    uint8_t getGreenHue();
    uint8_t getBlueHue();

protected:
    LED _r, _g, _b;
    LedCycles _cycle = RED;
    uint8_t _min_interval = MIN_INTERVAL;
    uint8_t _max_interval = MAX_INTERVAL;
    const float _TIME_MOD_INC = 1.0f/51;
    ControllerModes _mode = MODE_IDLE;
    float _bright = 1.0f;
    HueValues _hue{};
    uint8_t _interval = _min_interval;

    using LEDFunc = void (RGBController::*)();

    static const LEDFunc _functions[MODE_COUNT];
};