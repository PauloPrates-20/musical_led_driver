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

void MusicalRGB::read_input() {
    _readings.bass = analogRead(_bass_pin);
    _readings.mid = analogRead(_mid_pin);
    _readings.high = analogRead(_high_pin);
}

void MusicalRGB::decay() {
    static uint64_t last_decay = 0;

    _readings.bass = max(0, (_musical_hues.r - 5));
    _readings.mid = max(0, (_musical_hues.g - 5));
    _readings.high = max(0, (_musical_hues.b - 5));
}

void MusicalRGB::increase(unsigned int cycles) {
    static unsigned int count = 0;
    float percent = 1.0f/cycles;
    static HueValues target{};
    static int16_t r_diff = 0;
    static int16_t g_diff = 0;
    static int16_t b_diff = 0;

    if(count == 0) {
        target = {
            (uint8_t)map(_readings.bass, 0, 4095, 0, 255),
            (uint8_t)map(_readings.mid, 0, 4095, 0, 255),
            (uint8_t)map(_readings.high, 0, 4095, 0, 255),
        };
        r_diff = target.r - _musical_hues.r;
        g_diff = target.g - _musical_hues.g;
        b_diff = target.b - _musical_hues.b;
    }

    _musical_hues.r += r_diff*percent;
    _musical_hues.g += g_diff*percent;
    _musical_hues.b += b_diff*percent;

    count = ++count % cycles;
}

void MusicalRGB::musical() {
    static uint64_t last_read = 0;
    static uint64_t last_change = 0;
    static unsigned int count = 0;
    const int RISE_CYCLES = 10;

    if(_detect != AUDIO_CONNECTED) {
        idle();
        DEBUG(Serial.println("AUDIO NOT CONNECTED"););
        return;
    }

    if(millis() - last_read >= MAX_INTERVAL) {
        read_input();
        last_read = millis();
        count = 0;
    }

    if(millis() - last_change >= MIN_INTERVAL) {
        if(count < RISE_CYCLES) {
            increase(RISE_CYCLES);
            count++;
        } else {
            decay();
        }
    }

    if(is_hue_low()) {
        idle();
        DEBUG(Serial.println("STANDBY"););
        return;
    }

    _r.write((uint8_t)(_musical_hues.r*_bright));
    _g.write((uint8_t)(_musical_hues.g*_bright));
    _b.write((uint8_t)(_musical_hues.b*_bright));

    DEBUG(Serial.print("Red (BASS_IN): ");
        Serial.println(_readings.bass);
        Serial.print("Green (MID_IN): ");
        Serial.println(_readings.mid);
        Serial.print("Blue (HIGH_IN): ");
        Serial.println(_readings.high);

        Serial.print("Converted Red: ");
        Serial.println(_musical_hues.r);
        Serial.print("Converted Green: ");
        Serial.println(_musical_hues.g);
        Serial.print("Converted Blue: ");
        Serial.println(_musical_hues.b);
    );
}

bool MusicalRGB::read_detect() {
    return digitalRead(_detect_pin);
}

void MusicalRGB::dispatch() {
    (this->*_functions[_mode])();
}

void MusicalRGB::loop() {
    _detect = read_detect();

    if(_mode == MODE_MUSIC) {
        _min_interval = 0;
        _interval = (is_hue_low() || _detect != AUDIO_CONNECTED)? MIN_INTERVAL : 0;
    } else {
        _min_interval = MIN_INTERVAL;
    }

    RGBController::loop();
}

bool MusicalRGB::is_hue_low() {
    const int MIN_POWER = 25;

    return _readings.bass < MIN_POWER && _readings.mid < MIN_POWER && _readings.high < MIN_POWER;
}