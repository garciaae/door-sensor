#pragma once

#include <Arduino.h>

struct RtcData {
    uint32_t magic;
    uint8_t  bssid[6];
    uint8_t  channel;
    uint32_t bootCount;
};

bool wifiConnect();
void wifiDisconnect();
RtcData& getRtcData();
