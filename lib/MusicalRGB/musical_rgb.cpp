#include "musical_rgb.h"

#define AUDIO_CONNECTED LOW

const MusicalRGB::LEDFunc MusicalRGB::_functions[ControllerModes::MODE_COUNT] = {
    &MusicalRGB::idle,
    &MusicalRGB::rgb,
    &MusicalRGB::write,
    &MusicalRGB::red,
    &MusicalRGB::green,
    &MusicalRGB::blue,
    &MusicalRGB::on,
    &MusicalRGB::musical,
    &MusicalRGB::off,
};

void MusicalRGB::get_sound() {
    _sampler.get_readings(_readings);
    _musical_hues = HueValues{
        (uint16_t)_readings.bass,
        (uint16_t)_readings.mid,
        (uint16_t)_readings.high,
    };
}

void MusicalRGB::musical() {
    if(_detect != AUDIO_CONNECTED) {
        idle();
        DEBUG("AUDIO NOT CONNECTED");
        return;
    }

    get_sound();

    if(is_hue_low()) {
        if(millis() - _last_standby >= 5000) {
            idle();
            DEBUG("STANDBY");
            return;
        }
    } else {
        _last_standby = millis();
    }

    _r.write((_musical_hues.r*_bright));
    _g.write((_musical_hues.g*_bright));
    _b.write((_musical_hues.b*_bright));

    DEBUG("Red (bass_in): %d\nGreen (mid_in): %d\nBlue (high_in): %d", _readings.bass, _readings.mid, _readings.high);
    DEBUG("HUE Red: %d\nHUE Green: %d\nHUE Blue: %d", _musical_hues.r, _musical_hues.g, _musical_hues.b);
}

bool MusicalRGB::read_detect() {
    return digitalRead(_detect_pin);
}

void MusicalRGB::dispatch() {
    (this->*_functions[_mode])();
}

void MusicalRGB::loop() {
    if(_mode == MODE_MUSIC) {
        uint64_t time_ms = 1000.0/_refresh_rate;
        _detect = read_detect();
        _sampler.loop();
        _min_interval = time_ms;
        _interval = (is_hue_low() || _detect != AUDIO_CONNECTED)? MIN_INTERVAL : _min_interval;
    } else {
        _min_interval = MIN_INTERVAL;
    }

    RGBController::loop();
}

bool MusicalRGB::is_hue_low() {
    const int MIN_POWER = 25;

    return _musical_hues.r < MIN_POWER && _musical_hues.g < MIN_POWER && _musical_hues.b < MIN_POWER;
}