#include <Arduino.h>
#include "rgb_controller.h"
#include "storage.h"

const RGBController::LEDFunc RGBController::_functions[ControllerModes::MODE_COUNT] = {
    &RGBController::idle,
    &RGBController::rgb,
    &RGBController::write,
    &RGBController::red,
    &RGBController::green,
    &RGBController::blue,
    &RGBController::on,
    &RGBController::idle,
    &RGBController::off,
};

void RGBController::begin() {
    if(Storage::RGBConfigAvailable()) {
        Serial.println("RGB config available.");
        RGBConfig config = Storage::getRGBConfig();
        
        _hue.r = config.r;
        _hue.g = config.g;
        _hue.b = config.b;
        _bright = config.brightness;
        _interval = config.interval;
        _mode = config.mode;

        return;
    }

    Serial.println("RGB config unavailable.");
}

void RGBController::idle() {
    uint8_t var = _r.get_max_power()/51;

    switch(_cycle) {
        case RED:
            if(_r.get_state() == OFF || _r.get_state() == INCREASING) {
                _r.increase(var, _bright);
            } else if(_r.get_state() == ON || _r.get_state() == DECREASING) {
                if(_g.get_state() != ON) {
                    _g.increase(var, _bright);
                } else {
                    _r.decrease(var, _bright);
                }
            }

            if(_r.get_state() == OFF) _cycle = GREEN;
            break;
        case GREEN:
            if(_g.get_state() == OFF || _g.get_state() == INCREASING) {
                _g.increase(var, _bright);
            } else if(_g.get_state() == ON || _g.get_state() == DECREASING) {
                if(_b.get_state() != ON) {
                    _b.increase(var, _bright);
                } else {
                    _g.decrease(var, _bright);
                }
            }

            if(_g.get_state() == OFF) _cycle = BLUE;
            break;
        case BLUE:
            if(_b.get_state() == OFF || _b.get_state() == INCREASING) {
                _b.increase(var, _bright);
            } else if(_b.get_state() == ON || _b.get_state() == DECREASING) {
                if(_r.get_state() != ON) {
                    _r.increase(var, _bright);
                } else {
                    _b.decrease(var, _bright);
                }
            }

            if(_b.get_state() == OFF) _cycle = RED;
            break;
    }
}

void RGBController::rgb() {
    uint8_t var = _r.get_max_power()/51;

    switch(_cycle) {
        case RED:
            if(_r.get_state() == OFF || _r.get_state() == INCREASING) {
                _r.increase(var, _bright);
            } else if(_r.get_state() == ON || _r.get_state() == DECREASING) {
                _r.decrease(var, _bright);
            }

            if(_r.get_state() == OFF) _cycle = GREEN;
            break;
        case GREEN:
            if(_g.get_state() == OFF || _g.get_state() == INCREASING) {
                _g.increase(var, _bright);
            } else if(_g.get_state() == ON || _g.get_state() == DECREASING) {
                _g.decrease(var, _bright);
            }

            if(_g.get_state() == OFF) _cycle = BLUE;
            break;
        case BLUE:
            if(_b.get_state() == OFF || _b.get_state() == INCREASING) {
                _b.increase(var, _bright);
            } else if(_b.get_state() == ON || _b.get_state() == DECREASING) {
                _b.decrease(var, _bright);
            }

            if(_b.get_state() == OFF) _cycle = RED;
            break;
    }
}

void RGBController::on() {
    if(_interval == 0) {
        _r.write(_r.get_max_power()*_bright);
        _g.write(_g.get_max_power()*_bright);
        _b.write(_b.get_max_power()*_bright);
        return;
    }

    uint8_t var = _r.get_max_power()/51;
    if(_r.get_state() == OFF || _r.get_state() == INCREASING) {
        _r.increase(var, _bright);
        _g.increase(var, _bright);
        _b.increase(var, _bright);
    } else if(_r.get_state() == ON || _r.get_state() == DECREASING) {
        _r.decrease(var, _bright);
        _g.decrease(var, _bright);
        _b.decrease(var, _bright);
    }
}

void RGBController::off() {
    _r.off();
    _g.off();
    _b.off();
}

void RGBController::red() {
    _g.off();
    _b.off();

    if(_interval == 0) {
        _r.write(_r.get_max_power()*_bright);
        return;
    }

    uint8_t var = _r.get_max_power()/51;
    if(_r.get_state() == OFF || _r.get_state() == INCREASING) {
        _r.increase(var, _bright);
    } else if(_r.get_state() == ON || _r.get_state() == DECREASING) {
        _r.decrease(var, _bright);
    }
}

void RGBController::green() {
    _r.off();
    _b.off();

    if(_interval == 0) {
        _g.write(_g.get_max_power()*_bright);
        return;
    }

    uint8_t var = _r.get_max_power()/51;
    if(_g.get_state() == OFF || _g.get_state() == INCREASING) {
        _g.increase(var, _bright);
    } else if(_g.get_state() == ON || _g.get_state() == DECREASING) {
        _g.decrease(var, _bright);
    }
}

void RGBController::blue() {
    _r.off();
    _g.off();
    
    if(_interval == 0) {
        _b.write(_b.get_max_power()*_bright);
        return;
    }

    uint8_t var = _r.get_max_power()/51;
    if(_b.get_state() == OFF || _b.get_state() == INCREASING) {
        _b.increase(var, _bright);
    } else if(_b.get_state() == ON || _b.get_state() == DECREASING) {
        _b.decrease(var, _bright);
    }
}

void RGBController::setMode(ControllerModes mode) {
    _mode = mode;
}

ControllerModes RGBController::getMode() {
    return _mode;
}

void RGBController::setInterval(uint8_t interval_ms) {
    _interval = min(_max_interval, interval_ms);
}

uint8_t RGBController::getInterval() {
    return _interval;
}

void RGBController::setBrightness(float brightness) {
    _bright = min(1.0f, brightness);
}

float RGBController::getBrightness() {
    return _bright;
}

void RGBController::setRedHue(uint16_t val) {
    _hue.r = min(_r.get_max_power(), val);
}

void RGBController::setGreenHue(uint16_t val) {
    _hue.g = min(_g.get_max_power(), val);
}

void RGBController::setBlueHue(uint16_t val) {
    _hue.b = min(_b.get_max_power(), val);
}

uint16_t RGBController::getRedHue() {
    return _hue.r;
}

uint16_t RGBController::getGreenHue() {
    return _hue.g;
}

uint16_t RGBController::getBlueHue() {
    return _hue.b;
}

void RGBController::write() {
    if(_interval == 0) {
        _time_mod = 1.0f;
    } else {
        if(_mod_dir == DIR_UP) {
            _time_mod = min(1.0f, _time_mod + _TIME_MOD_INC);
        } else if(_mod_dir == DIR_DOWN) {
            _time_mod = max(0.0f, _time_mod - _TIME_MOD_INC);
        }

        if(_time_mod == 1.0f) {
            _mod_dir = DIR_DOWN;
        } else if(_time_mod == 0.0f) {
            _mod_dir = DIR_UP;
        }
    }

    _r.write(_hue.r*_bright*_time_mod);
    _g.write(_hue.g*_bright*_time_mod);
    _b.write(_hue.b*_bright*_time_mod);
}

void RGBController::dispatch() {
    (this->*_functions[_mode])();
}

void RGBController::loop() {
    if(_mode == MODE_IDLE || _mode == MODE_RGB || _mode == MODE_MUSIC) {
        _interval = max(_min_interval, _interval);
    }

    if(millis() - _last_loop >= _interval) {
        dispatch();
        _last_loop = millis();
    }
}

void RGBController::reset() {
    _mode = MODE_IDLE;
    _cycle = RED;
    _r.reset();
    _g.reset();
    _b.reset();
}