#include "musical_rgb.h"

// #define DEBUG

#define MIN_INTERVAL (uint8_t)10
#define MAX_INTERVAL (uint8_t)250
#define TIME_MOD_INC (1.0f/51)
#define AUDIO_CONNECTED LOW

#ifdef DEBUG
static uint64_t last_debug = millis();
static bool printed = false;
#endif

using LEDFunc = void (MusicalRGB::*)();

LEDFunc musical_functions[ControllerModes::MODE_COUNT] = {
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

void MusicalRGB::musical() {
    if(_detect != AUDIO_CONNECTED || (_readings.bass < 40 && _readings.mid < 40 && _readings.high < 40)) {
        idle();
#ifdef DEBUG
        if(millis() - last_debug >= 1*1000) {
            Serial.println("AUDIO NOT CONNECTED");
            printed = true;
        }
#endif
        return;
    }

#ifdef DEBUG
    if(millis() - last_debug >= 1*1000) {
        Serial.print("Red (BASS_IN): ");
        Serial.println(analogRead(_bass_pin));
        Serial.print("Green (MID_IN): ");
        Serial.println(analogRead(_mid_pin));
        Serial.print("Blue (HIGH_IN): ");
        Serial.println(analogRead(_high_pin));
        printed = true;
    }
#endif
    _r.write((uint8_t)(_readings.bass*_bright));
    _g.write((uint8_t)(_readings.mid*_bright));
    _b.write((uint8_t)(_readings.high*_bright));
}

bool MusicalRGB::read_detect() {
    return digitalRead(_detect_pin);
}

void MusicalRGB::loop() {
    static uint64_t last = 0;
    static uint64_t decay = 0;
    static uint64_t last_read = 0;

    _detect = read_detect();

    if(_detect == AUDIO_CONNECTED && millis() - last_read >= 150) {
        _readings.bass = (uint8_t)map(analogRead(_bass_pin), 0, 4095, 0, 255);
        _readings.mid = (uint8_t)map(analogRead(_mid_pin), 0, 4095, 0, 255);
        _readings.high = (uint8_t)map(analogRead(_high_pin), 0, 4095, 0, 255);
        last_read = millis();
    }

    if(millis() - decay >= MIN_INTERVAL) {
        _readings.bass = max(0, (_readings.bass - 5));
        _readings.mid = max(0, (_readings.mid - 5));
        _readings.high = max(0, (_readings.high - 5));
        decay = millis();
    }

    if(_mode == MODE_IDLE || _mode == MODE_RGB || _mode == MODE_MUSIC) {
        _interval = max(MIN_INTERVAL, _interval);
    }

    if(millis() - last >= _interval) {
        (this->*musical_functions[_mode])();
        last = millis();
    }

#ifdef DEBUG
    if(printed) {
        printed = false;
        last_debug = millis();
    }
#endif
}