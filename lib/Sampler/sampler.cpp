#include "sampler.h"

void Sampler::get_readings(MusicalReadings &buffer, bool reset) {
    if(_acc == 0) {
        return;
    }

    const int THRESH = (4095/5);
    const int THRESH_BAND = THRESH * 0.4f; // largura da zona de transicao suave em torno do threshold

    uint16_t bass_mean = _readings.bass/_acc;
    uint16_t mid_mean = _readings.mid/_acc;
    uint16_t high_mean = _readings.high/_acc;

    float bass_val = attenuate(bass_mean, THRESH, THRESH_BAND);
    float mid_val  = attenuate(mid_mean, THRESH, THRESH_BAND);
    float high_val = attenuate(high_mean, THRESH, THRESH_BAND);

    // Suavizacao temporal (envelope follower): cada leitura se aproxima da anterior de forma
    // gradual, em vez de saltar direto pro novo valor. Isso suaviza o decaimento das cores.
    _smoothed_bass += (bass_val - _smoothed_bass) * _smoothing;
    _smoothed_mid  += (mid_val  - _smoothed_mid)  * _smoothing;
    _smoothed_high += (high_val - _smoothed_high) * _smoothing;

    buffer.bass = (uint32_t)_smoothed_bass;
    buffer.mid = (uint32_t)_smoothed_mid;
    buffer.high = (uint32_t)_smoothed_high;

    if(reset) {
        _readings = MusicalReadings{};
        _acc = 0;
    }
}

float Sampler::attenuate(uint16_t value, int thresh, int band) const {
    const int lower = thresh - band;
    const int upper = thresh + band;

    if(value >= upper) {
        return value;
    }
    if(value <= lower) {
        return value/_atten;
    }

    // Dentro da zona de transicao: interpola suavemente entre o valor atenuado e o valor cheio,
    // eliminando o salto brusco que existia com o corte fixo exatamente no threshold.
    float t = (float)(value - lower) / (float)(upper - lower);
    float atten_factor = (1.0f/_atten) + t*(1.0f - (1.0f/_atten));
    return value*atten_factor;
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