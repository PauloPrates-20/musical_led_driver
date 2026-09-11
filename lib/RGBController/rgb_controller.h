#pragma once

#include <stdint.h>
#include "led.h"
#include "../../include/config.h"

#define MIN_INTERVAL (uint8_t)10
#define MAX_INTERVAL (uint8_t)250

struct HueValues {
    uint16_t r = 4095;
    uint16_t g = 4095;
    uint16_t b = 4095;

    HueValues() = default;
    HueValues(uint16_t _r, uint16_t _g, uint16_t _b) : r(_r), g(_g), b(_b) {}
};

enum ModDirs {
    DIR_UP,
    DIR_DOWN,
};

class RGBController {
public:
    RGBController(uint8_t r_pin, uint8_t g_pin, uint8_t b_pin)
    : _r(r_pin), _g(g_pin), _b(b_pin) {}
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
    void setRedHue(uint16_t val);
    void setGreenHue(uint16_t val);
    void setBlueHue(uint16_t val);
    uint16_t getRedHue();
    uint16_t getGreenHue();
    uint16_t getBlueHue();

protected:
    LED _r, _g, _b;
    LedCycles _cycle = RED;
    uint8_t _min_interval = MIN_INTERVAL;
    uint8_t _max_interval = MAX_INTERVAL;
    const float _TIME_MOD_INC = 1.0f/51;
    float _time_mod = 1.0f;
    ModDirs _mod_dir = DIR_DOWN;
    ControllerModes _mode = MODE_IDLE;
    float _bright = 1.0f;
    HueValues _hue{};
    uint8_t _interval = _min_interval;
    uint64_t _last_loop = 0;

    using LEDFunc = void (RGBController::*)();

    static const LEDFunc _functions[MODE_COUNT];
};