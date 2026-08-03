#pragma once

#include <stdint.h>
#include "rgb_controller.h"

struct WiFiConfig {
    char ssid[64];
    char passwd[64];
};

struct RGBConfig {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t brightness;
    uint8_t interval;
    ControllerModes mode;
};

namespace Storage {
    void saveWiFiConfig(const char *ssid, const char *psswd);
    WiFiConfig getWiFiConfig();
    void saveRGBConfig(RGBConfig rgb);
    RGBConfig getRGBConfig();
    void clearWiFiConfig();
};