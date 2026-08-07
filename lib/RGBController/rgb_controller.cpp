#include <Arduino.h>
#include "rgb_controller.h"
#include "storage.h"

#define MIN_INTERVAL (uint8_t)10
#define MAX_INTERVAL (uint8_t)250
#define TIME_MOD_INC (1.0f/51)

using LEDFunc = void (RGBController::*)();

LEDFunc functions[ControllerModes::MODE_COUNT] = {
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

RGBController::RGBController(uint8_t r, uint8_t g, uint8_t b) :
    _r(r), _g(g), _b(b), _cycle(RED), _mode(MODE_IDLE), _interval(MIN_INTERVAL), _bright(1.0f),
    _hue(HueValues{.r = 255, .g = 255, .b = 255}) {}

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
    uint8_t var = 5;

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
    uint8_t var = 5;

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
        _r.write((uint8_t)(_r.get_max_power()*_bright));
        _g.write((uint8_t)(_g.get_max_power()*_bright));
        _b.write((uint8_t)(_b.get_max_power()*_bright));
        return;
    }

    uint8_t var = 5;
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
        _r.write((uint8_t)(_r.get_max_power()*_bright));
        return;
    }

    uint8_t var = 5;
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
        _g.write((uint8_t)(_g.get_max_power()*_bright));
        return;
    }

    uint8_t var = 5;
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
        _b.write((uint8_t)(_b.get_max_power()*_bright));
        return;
    }

    uint8_t var = 5;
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
    _interval = min(MAX_INTERVAL, interval_ms);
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

void RGBController::setRedHue(uint8_t val) {
    _hue.r = min(_r.get_max_power(), val);
}

void RGBController::setGreenHue(uint8_t val) {
    _hue.g = min(_g.get_max_power(), val);
}

void RGBController::setBlueHue(uint8_t val) {
    _hue.b = min(_b.get_max_power(), val);
}

uint8_t RGBController::getRedHue() {
    return _hue.r;
}

uint8_t RGBController::getGreenHue() {
    return _hue.g;
}

uint8_t RGBController::getBlueHue() {
    return _hue.b;
}

enum ModDirs {
    DIR_UP,
    DIR_DOWN,
};

void RGBController::write() {
    static float time_mod = 1.0f;
    static ModDirs mod_dir = DIR_DOWN;

    if(_interval == 0) {
        time_mod = 1.0f;
    } else {
        if(mod_dir == DIR_UP) {
            time_mod = min(1.0f, time_mod + TIME_MOD_INC);
        } else if(mod_dir == DIR_DOWN) {
            time_mod = max(0.0f, time_mod - TIME_MOD_INC);
        }

        if(time_mod == 1.0f) {
            mod_dir = DIR_DOWN;
        } else if(time_mod == 0.0f) {
            mod_dir = DIR_UP;
        }
    }

    _r.write((uint8_t)(_hue.r*_bright*time_mod));
    _g.write((uint8_t)(_hue.g*_bright*time_mod));
    _b.write((uint8_t)(_hue.b*_bright*time_mod));
}

void RGBController::loop() {
    static uint64_t last = 0;
    if(_mode == MODE_IDLE || _mode == MODE_RGB || _mode == MODE_MUSIC) {
        _interval = max(MIN_INTERVAL, _interval);
    }

    if(millis() - last >= _interval) {
        (this->*functions[_mode])();
        last = millis();
    }
}

void RGBController::reset() {
    _mode = MODE_IDLE;
    _cycle = RED;
    _r.reset();
    _g.reset();
    _b.reset();
}