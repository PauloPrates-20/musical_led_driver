#include <Arduino.h>
#include "config.h"
#include "rgb_controller.h"
#include "web.h"

RGBController rgb(R_GATE, G_GATE, B_GATE);

void setup() {
    Serial.begin(115200);
    pinMode(DETECT_PIN, INPUT_PULLUP);
    digitalWrite(DETECT_PIN, HIGH);
    InitServer("ARN", "Am7(9)/G#");
}

void loop() {
    // put your main code here, to run repeatedly:
    rgb.loop();
    server.handleClient();
}