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
    Sampler(uint8_t bass_in, uint8_t mid_in, uint8_t high_in, uint8_t resolution_bits = 12, uint32_t freq_hz = 5000,
        float attenuation = 50.0f, float smoothing = 0.3f) :
        _bass_in(bass_in), _mid_in(mid_in), _high_in(high_in), _freq_hz(freq_hz),
        _atten(attenuation), _smoothing(smoothing)
    {
        analogReadResolution(resolution_bits);
        pinMode(_bass_in, INPUT);
        pinMode(_mid_in, INPUT);
        pinMode(_high_in, INPUT);
    }

    void get_readings(MusicalReadings &buffer, bool reset = true);
    void loop();

    // Atenuador variável: controla o quanto os valores abaixo do threshold sao reduzidos.
    // Quanto maior, mais a cor da frequencia dominante e acentuada em relacao aos harmonicos fracos.
    void set_attenuation(float atten) { _atten = atten; }
    float get_attenuation() const { return _atten; }

    // Suavizacao temporal (envelope follower), de 0.01 a 1.0.
    // 1.0 = resposta imediata (sem suavizacao). Valores baixos (ex: 0.1) = decaimento de cor bem suave.
    void set_smoothing(float smoothing) { _smoothing = constrain(smoothing, 0.01f, 1.0f); }
    float get_smoothing() const { return _smoothing; }

protected:
    uint8_t _bass_in, _mid_in, _high_in;
    uint32_t _freq_hz;
    uint64_t _last_loop = 0;
    MusicalReadings _readings{};
    uint32_t _acc = 0;

    float _atten;
    float _smoothing;
    float _smoothed_bass = 0.0f;
    float _smoothed_mid = 0.0f;
    float _smoothed_high = 0.0f;

    float attenuate(uint16_t value, int thresh, int band) const;
};