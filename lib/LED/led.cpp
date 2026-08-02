#include <Arduino.h>
#include "led.h"

#define MAX_POWER 255

LED::LED(uint8_t pin) :
    _pin(pin), _power(0), _max_power(MAX_POWER), _empty(false), _full(false), _state(OFF)
{
    analogWrite(_pin, 0);
}

void LED::increase(uint8_t value, float scale) {
    _power = min(_power + value, (int)_max_power);
    analogWrite(_pin, map(_power, 0, _max_power, 0, (uint8_t)(_max_power*scale)));
    _update_state(INCR);
}

void LED::decrease(uint8_t value, float scale) {
    _power = max(0, _power - value);
    analogWrite(_pin, map(_power, 0, _max_power, 0, (uint8_t)(_max_power*scale)));
    _update_state(DECR);
}

void LED::on() {
    analogWrite(_pin, _max_power);
    _state = ON;
}

void LED::off() {
    analogWrite(_pin, 0);
    _state = OFF;
}

void LED::write(uint8_t val) {
    static uint8_t last = 0;

    analogWrite(_pin, val);

    if(val == 0) _state = OFF;
    else if(val == _max_power) _state = ON;
    else _state = val >= last? INCREASING : DECREASING;

    last = val;
}

void LED::_update_state(LedDir dir) {
    _empty = _power == 0;
    _full = _power == _max_power;

    switch(dir) {
        case INCR:
            _state = _power == _max_power? ON : INCREASING;
            break;
        case DECR:
            _state = _power == 0? OFF : DECREASING;
            break;
    }
}

uint8_t LED::get_power() {
    return _power;
}

bool LED::is_empty() {
    return _empty;
}

bool LED::is_full() {
    return _full;
}

LedStates LED::get_state() {
    return _state;
}

void LED::reset() {
    _max_power = MAX_POWER;
    _power = 0;
    _state = OFF;
    _empty = true;
    _full = false;
    analogWrite(_pin, _power);
}

void LED::set_max_power(uint8_t max) {
    _max_power = min(MAX_POWER, (int)max);
}

uint8_t LED::get_max_power() {
    return _max_power;
}