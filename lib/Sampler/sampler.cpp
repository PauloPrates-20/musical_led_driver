#include "sampler.h"

void Sampler::get_readings(MusicalReadings &buffer, bool reset) {
    if(_acc == 0) {
        return;
    }

    const int MIN_POWER = (4095)/4;
    
    uint16_t bass_mean = _readings.bass/_acc;
    uint16_t mid_mean = _readings.mid/_acc;
    uint16_t high_mean = _readings.high/_acc;

    buffer.bass = (bass_mean > MIN_POWER)? bass_mean : 0; 
    buffer.mid = (mid_mean > MIN_POWER)? mid_mean : 0;
    buffer.high = (high_mean > MIN_POWER)? high_mean : 0;

    if(reset) {
        _readings = MusicalReadings{};
        _acc = 0;
    }
}

void Sampler::loop() {
    const uint64_t time_us = 1000000.0/_freq_hz;

    if(micros() - _last_loop < time_us) {
        return;
    }

    _readings.bass += analogRead(_bass_in);
    _readings.mid += analogRead(_mid_in);
    _readings.high += analogRead(_high_in);
    _acc++;
    _last_loop = micros();
}