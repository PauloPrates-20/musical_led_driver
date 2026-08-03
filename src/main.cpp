#include <Arduino.h>
#include "config.h"
#include "rgb_controller.h"
#include "web.h"
#include "wifiManager.h"

RGBController rgb(R_GATE, G_GATE, B_GATE);

void setup() {
    Serial.begin(115200);
    rgb.begin();
    pinMode(DETECT_PIN, INPUT_PULLUP);
    digitalWrite(DETECT_PIN, HIGH);
    WiFiManager::start();
    InitServer();
}

void loop() {
    // put your main code here, to run repeatedly:
    rgb.loop();
    WiFiManager::loop();
    server.handleClient();
}