#include <Arduino.h>
#include "config.h"
#include "rgb_controller.h"

RGBController rgb(R_GATE, G_GATE, B_GATE);

void setup() {
    pinMode(DETECT_PIN, INPUT_PULLUP);
    digitalWrite(DETECT_PIN, HIGH);
}

void loop() {
    // put your main code here, to run repeatedly:
    rgb.idle(30);
}