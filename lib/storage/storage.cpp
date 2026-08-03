#include "storage.h"
#include <Preferences.h>

static Preferences config;

namespace Storage {
    void saveWiFiConfig(const char *ssid, const char *passwd) {
        config.begin("config", false);

        WiFiConfig data{};
        strcpy(data.ssid, ssid);
        strcpy(data.passwd, passwd);

        config.putBytes("wifi", &data, sizeof(data));

        config.end();
    }

    WiFiConfig getWiFiConfig() {
        config.begin("config", true);

        WiFiConfig data{};
        config.getBytes("wifi", &data, sizeof(data));
        
        config.end();

        return data;
    }

    void saveRGBConfig(RGBConfig rgb) {
        config.begin("config", false);

        config.putBytes("rgb", &rgb, sizeof(rgb));

        config.end();
    }

    RGBConfig getRGBConfig() {
        config.begin("config", true);

        RGBConfig data{};
        config.getBytes("rgb", &data, sizeof(data));

        config.end();
        
        return data;
    }

    void clearWiFiConfig() {
        config.begin("config", false);

        config.remove("wifi");
        
        config.end();
    }
};