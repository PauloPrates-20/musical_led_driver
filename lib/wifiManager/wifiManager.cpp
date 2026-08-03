#include "wifiManager.h"
#include "storage.h"
#include <WiFi.h>
#include <esp_wifi.h>
#include <ESPmDNS.h>

#define SECONDS(i) (i*1000)

static WiFiConfig credentials{};
static uint64_t timeout = 0;
static char apName[64];
static uint8_t base_mac[6];

static void start_ap() {
    IPAddress local_ip(192, 168, 4, 1);
    IPAddress gateway(192, 168, 1, 1);
    IPAddress subnet(255, 255, 0, 0);
    WiFi.mode(WIFI_AP);
    esp_err_t ret = esp_wifi_get_mac(WIFI_IF_AP, base_mac);
    sprintf(apName, "MUSILED-%02X%02X", base_mac[0], base_mac[1]);
    WiFi.softAPConfig(local_ip, gateway, subnet);
    WiFi.softAP(apName, "12345678");
}

namespace WiFiManager {
    void start() {
        start_ap();
        credentials = Storage::getWiFiConfig();

        if(credentials.ssid[0] && credentials.passwd[0]) {
            WiFi.disconnect();
            WiFi.mode(WIFI_STA);
            WiFi.begin(credentials.ssid, credentials.passwd);
        }
    }

    void loop() {
        static bool mdns_set = false;

        if(WiFi.getMode() == WIFI_STA) {
            if(WiFi.status() != WL_CONNECTED) {
                if(timeout == 0) {
                    timeout = millis();
                }

                if(timeout > 0 && (millis() - timeout >= SECONDS(10))) {
                    if(WiFi.getMode() != WIFI_AP) {
                        WiFi.disconnect();
                        start_ap();
                    }
    
                    timeout = 0;
                }
                return;
            }

            if(!mdns_set) {
                MDNS.begin(apName);
                MDNS.addService("_http", "_tcp", 80);
                mdns_set = true;
            }
        }
    }
}