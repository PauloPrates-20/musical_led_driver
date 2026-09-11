#pragma once

#include "../../include/config.h"
#include <Arduino.h>

struct MusicalReadings {
    uint32_t bass = 0;
    uint32_t mid = 0;
    uint32_t high = 0;
};

class Sampler {
public:
    Sampler(uint8_t bass_in, uint8_t mid_in, uint8_t high_in, uint8_t resolution_bits = 12, uint32_t freq_hz = 5000) :
        _bass_in(bass_in), _mid_in(mid_in), _high_in(high_in), _freq_hz(freq_hz)
    {
        analogReadResolution(resolution_bits);
        pinMode(_bass_in, INPUT);
        pinMode(_mid_in, INPUT);
        pinMode(_high_in, INPUT);
    }

    void get_readings(MusicalReadings &buffer, bool reset = true);
    void loop();
protected:
    uint8_t _bass_in, _mid_in, _high_in;
    uint32_t _freq_hz;
    uint64_t _last_loop = 0;
    MusicalReadings _readings{};
    uint32_t _acc = 0;
};