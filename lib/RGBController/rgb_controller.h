#pragma once

#include <stdint.h>
#include "led.h"

enum LedCycles {
    RED,
    GREEN,
    BLUE,
    CYCLES
};

class RGBController {
public:
    RGBController(uint8_t r_pin, uint8_t g_pin, uint8_t b_pin);
    void idle(uint64_t interval_ms);
    void on();
    void off();
    void red(uint8_t val);
    void green(uint8_t val);
    void blue(uint8_t val);
    void write(uint8_t r, uint8_t g, uint8_t b);

private:
    LED _r, _g, _b;
    LedCycles _cycle;
};