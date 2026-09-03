#pragma once

#include "../RGBController/rgb_controller.h"
#include <Arduino.h>

struct MusicalReadings {
    uint8_t bass = 0;
    uint8_t mid = 0;
    uint8_t high = 0;
};

class MusicalRGB : public RGBController {
public:
    MusicalRGB(uint8_t r_pin, uint8_t g_pin, uint8_t b_pin, uint8_t bass_pin, uint8_t mid_pin,
        uint8_t high_pin, uint8_t detect_pin)
        : _bass_pin(bass_pin), _mid_pin(mid_pin), _high_pin(high_pin),
        RGBController(r_pin, g_pin, b_pin), _detect_pin(detect_pin)
    {
        pinMode(_bass_pin, INPUT);
        pinMode(_mid_pin, INPUT);
        pinMode(_high_pin, INPUT);
        pinMode(_detect_pin, INPUT_PULLUP);

        digitalWrite(_detect_pin, HIGH);
        _detect = read_detect();
    }

    void musical();
    void dispatch() override;
    void loop() override;
protected:
    uint8_t _bass_pin, _mid_pin, _high_pin, _detect_pin;
    bool _detect;
    MusicalReadings _readings;

    bool read_detect();

    using LEDFunc = void (MusicalRGB::*)();

    static const LEDFunc _functions[MODE_COUNT];
};