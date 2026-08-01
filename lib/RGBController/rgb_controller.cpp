#include <Arduino.h>
#include "rgb_controller.h"

using LEDFunc = void (RGBController::*)();

LEDFunc functions[ControllerModes::MODE_COUNT] = {
    &RGBController::idle,
    &RGBController::red,
    &RGBController::green,
    &RGBController::blue,
    &RGBController::on,
    &RGBController::idle,
    &RGBController::idle,
    &RGBController::off,
};

RGBController::RGBController(uint8_t r, uint8_t g, uint8_t b) :
    _r(r), _g(g), _b(b), _cycle(RED), _mode(MODE_IDLE), _interval(10), _bright(255) {}

void RGBController::idle() {
    uint8_t var = 5;

    switch(_cycle) {
        case RED:
            if(_r.get_state() == OFF || _r.get_state() == INCREASING) {
                _r.increase(var);
            } else if(_r.get_state() == ON || _r.get_state() == DECREASING) {
                _r.decrease(var);
            }

            if(_r.get_state() == OFF) _cycle = GREEN;
            break;
        case GREEN:
            if(_g.get_state() == OFF || _g.get_state() == INCREASING) {
                _g.increase(var);
            } else if(_g.get_state() == ON || _g.get_state() == DECREASING) {
                _g.decrease(var);
            }

            if(_g.get_state() == OFF) _cycle = BLUE;
            break;
        case BLUE:
            if(_b.get_state() == OFF || _b.get_state() == INCREASING) {
                _b.increase(var);
            } else if(_b.get_state() == ON || _b.get_state() == DECREASING) {
                _b.decrease(var);
            }

            if(_b.get_state() == OFF) _cycle = RED;
            break;
    }
}

void RGBController::on() {
    _r.on();
    _g.on();
    _b.on();
}

void RGBController::off() {
    _r.off();
    _g.off();
    _b.off();
}

void RGBController::red() {
    _r.write(_bright);
    _g.off();
    _b.off();
}

void RGBController::green() {
    _r.off();
    _g.write(_bright);
    _b.off();
}

void RGBController::blue() {
    _r.off();
    _g.off();
    _b.write(_bright);
}

void RGBController::setMode(ControllerModes mode) {
    _mode = mode;
}

ControllerModes RGBController::getMode() {
    return _mode;
}

void RGBController::setInterval(uint64_t interval_ms) {
    _interval = interval_ms;
}

uint64_t RGBController::getInterval() {
    return _interval;
}

void RGBController::setBrightness(uint8_t brightness) {
    _bright = brightness;
}

uint8_t RGBController::getBrightness() {
    return _bright;
}

void RGBController::write(uint8_t r, uint8_t g, uint8_t b) {
    red();
    green();
    blue();
}

void RGBController::loop() {
    static uint64_t last = 0;

    if(millis() - last >= _interval) {
        (this->*functions[_mode])();
        last = millis();
    }
}

void RGBController::reset() {
    _mode = MODE_IDLE;
    _bright = 255;
    _cycle = RED;
    _interval = 10;
    _r.reset();
    _g.reset();
    _b.reset();
}