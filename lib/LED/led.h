#pragma once

#include <stdint.h>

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
    LED(uint8_t pin);
    void increase(uint8_t value = 1, float scale = 1.0f);
    void decrease(uint8_t value = 1, float scale = 1.0f);
    void on();
    void off();
    void write(uint8_t val);
    uint8_t get_power();
    bool is_full();
    bool is_empty();
    LedStates get_state();
    void reset();
    void set_max_power(uint8_t max);
    uint8_t get_max_power();
    
private:
    void _update_state(LedDir dir);

    uint8_t _pin;
    uint8_t _power;
    uint8_t _max_power;
    bool _empty;
    bool _full;
    LedStates _state;
};