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

private:
    LED _r, _g, _b;
    LedCycles _cycle;
};