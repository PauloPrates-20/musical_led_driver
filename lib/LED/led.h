#pragma once

#include <stdint.h>

#define LED_MAX_POWER (uint16_t)4095

enum LedStates {
    ON,
    OFF,
    INCREASING,
    DECREASING,
};

enum LedDir {
    INCR,
    DECR,
};

class LED {
public:
    LED(uint8_t pin, uint8_t resolution_bits = 12, uint32_t freq_hz = 1000) : _pin(pin) {
        analogWriteResolution(resolution_bits);
        analogWriteFrequency(freq_hz);
        write(0);
    }
    void increase(uint16_t value = 1, float scale = 1.0f);
    void decrease(uint16_t value = 1, float scale = 1.0f);
    void on();
    void off();
    void write(uint16_t val);
    uint16_t get_power();
    bool is_full();
    bool is_empty();
    LedStates get_state();
    void reset();
    void set_max_power(uint16_t max);
    uint16_t get_max_power();
    
private:
    void _update_state(LedDir dir);

    uint8_t _pin;
    uint16_t _power = 0, _max_power = 4095, _last_written = 0;
    bool _empty = false;
    bool _full = false;
    LedStates _state = OFF;
};