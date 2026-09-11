#include <Arduino.h>
#include "led.h"

void LED::increase(uint16_t value, float scale) {
    _power = min(_power + value, (int)_max_power);
    analogWrite(_pin, map(_power, 0, _max_power, 0, (uint16_t)(_max_power*scale)));
    _update_state(INCR);
}

void LED::decrease(uint16_t value, float scale) {
    _power = max(0, _power - value);
    analogWrite(_pin, map(_power, 0, _max_power, 0, (uint16_t)(_max_power*scale)));
    _update_state(DECR);
}

void LED::on() {
    write(_max_power);
}

void LED::off() {
    write(0);
}

void LED::write(uint16_t val) {
    analogWrite(_pin, val);

    if(val == 0) _state = OFF;
    else if(val == _max_power) _state = ON;
    else _state = val >= _last_written? INCREASING : DECREASING;

    _last_written = val;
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

uint16_t LED::get_power() {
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
    _max_power = (1 << _resolution_bits) - 1;
    _power = 0;
    _state = OFF;
    _empty = true;
    _full = false;
    _last_written = 0;
    write(_power);
}

void LED::set_max_power(uint16_t max) {
    _max_power = min<uint16_t>((1 << _resolution_bits) - 1, max);
}

uint16_t LED::get_max_power() {
    return _max_power;
}