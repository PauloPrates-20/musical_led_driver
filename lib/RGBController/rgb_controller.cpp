#include <Arduino.h>
#include "rgb_controller.h"

RGBController::RGBController(uint8_t r, uint8_t g, uint8_t b) :
    _r(r), _g(g), _b(b), _cycle(RED) {}

void RGBController::idle(uint64_t interval_ms) {
    static uint64_t last = 0;
    uint8_t var = 5;

    if(millis() - last >= interval_ms) {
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
        
        last = millis();
    }
}