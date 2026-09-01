#include <Arduino.h>
#include "config.h"
#include "musical_rgb.h"
#include "web.h"
#include "wifiManager.h"

MusicalRGB rgb(R_GATE, G_GATE, B_GATE, BASS_IN, MID_IN, HIGH_IN, DETECT_PIN);

void setup() {
    Serial.begin(115200);
    rgb.begin();
    WiFiManager::start();
    InitServer();
}

void loop() {
    // put your main code here, to run repeatedly:
    rgb.loop();
    WiFiManager::loop();
    server.handleClient();
}