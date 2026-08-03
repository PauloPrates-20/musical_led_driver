#pragma once

#include <stdint.h>
#include "../../include/config.h"

struct WiFiConfig {
    char ssid[64];
    char passwd[64];
};

struct RGBConfig {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    float brightness;
    uint8_t interval;
    ControllerModes mode;
};

namespace Storage {
    void saveWiFiConfig(const char *ssid, const char *psswd);
    WiFiConfig getWiFiConfig();
    void saveRGBConfig(RGBConfig rgb);
    RGBConfig getRGBConfig();
    bool RGBConfigAvailable();
    bool WiFiConfigAvailable();
    void clearWiFiConfig();
    void clearRGBConfig();
};