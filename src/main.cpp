#include <Arduino.h>
#include "config.h"
#include "musical_rgb.h"
#include "web.h"
#include "wifiManager.h"

MusicalRGB rgb(R_GATE, G_GATE, B_GATE, BASS_IN, MID_IN, HIGH_IN, DETECT_PIN);
#ifdef DEBUG_MODE

uint32_t loop_acc = 0;
uint32_t timer_ms = 0;

#endif

void setup() {
    Serial.begin(115200);
    rgb.begin();
    WiFiManager::start();
    InitServer();
}

void loop() {
    rgb.loop();
    WiFiManager::loop();

#ifdef DEBUG_MODE
    loop_acc++;
    if(millis() - timer_ms >= 1000) {
        DEBUG("Loops per sec: %d", loop_acc);
        loop_acc = 0;
        timer_ms = millis();
    }
#endif
}