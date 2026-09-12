#pragma once

#include "../RGBController/rgb_controller.h"
#include <Arduino.h>
#include "../Sampler/sampler.h"

class MusicalRGB : public RGBController {
public:
    MusicalRGB(uint8_t r_pin, uint8_t g_pin, uint8_t b_pin, uint8_t bass_pin, uint8_t mid_pin,
        uint8_t high_pin, uint8_t detect_pin)
        : RGBController(r_pin, g_pin, b_pin), _sampler(bass_pin, mid_pin, high_pin), _detect_pin(detect_pin)
    {
        pinMode(_detect_pin, INPUT_PULLUP);

        digitalWrite(_detect_pin, HIGH);
        _detect = read_detect();
    }

    void musical();
    void dispatch() override;
    void loop() override;

protected:
    Sampler _sampler;
    uint8_t _detect_pin;
    bool _detect;
    MusicalReadings _readings{};
    HueValues _musical_hues{0, 0, 0};
    uint32_t _refresh_rate = 144;
    uint64_t _last_standby = 0;

    bool read_detect();
    void get_sound();
    bool is_hue_low();

    using LEDFunc = void (MusicalRGB::*)();

    static const LEDFunc _functions[MODE_COUNT];
};