#include "wifi_manager.h"
#include "config.h"
#include <ESP8266WiFi.h>

static RtcData rtcData;

RtcData& getRtcData() {
    return rtcData;
}

static bool readRtcMemory() {
    return ESP.rtcUserMemoryRead(0, (uint32_t*)&rtcData, sizeof(rtcData));
}

static void writeRtcMemory() {
    ESP.rtcUserMemoryWrite(0, (uint32_t*)&rtcData, sizeof(rtcData));
}

static void configureStaticIP() {
    IPAddress ip, gateway, subnet, dns;
    ip.fromString(STATIC_IP);
    gateway.fromString(GATEWAY_IP);
    subnet.fromString(SUBNET_MASK);
    dns.fromString(DNS_IP);
    WiFi.config(ip, gateway, subnet, dns);
}

bool wifiConnect() {
    WiFi.mode(WIFI_STA);
    WiFi.persistent(false);
    configureStaticIP();

    bool rtcValid = readRtcMemory() && rtcData.magic == RTC_MAGIC;

    if (rtcValid) {
        // Fast connect: use cached BSSID and channel
        WiFi.begin(WIFI_SSID, WIFI_PASS, rtcData.channel, rtcData.bssid, true);
        rtcData.bootCount++;
    } else {
        // First boot or RTC corrupted: full scan
        WiFi.begin(WIFI_SSID, WIFI_PASS);
        rtcData.bootCount = 1;
    }

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > WIFI_TIMEOUT_MS) {
            if (rtcValid) {
                // Cached data might be stale, retry with full scan
                WiFi.disconnect();
                delay(10);
                WiFi.begin(WIFI_SSID, WIFI_PASS);
                start = millis();
                rtcValid = false;
                while (WiFi.status() != WL_CONNECTED) {
                    if (millis() - start > WIFI_TIMEOUT_MS) {
                        return false;
                    }
                    delay(50);
                }
                break;
            }
            return false;
        }
        delay(50);
    }

    // Save BSSID and channel for next fast connect
    rtcData.magic = RTC_MAGIC;
    memcpy(rtcData.bssid, WiFi.BSSID(), 6);
    rtcData.channel = WiFi.channel();
    writeRtcMemory();

    return true;
}

void wifiDisconnect() {
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
}
