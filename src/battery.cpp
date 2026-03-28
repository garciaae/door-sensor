#include "battery.h"
#include "config.h"
#include <Arduino.h>

ADC_MODE(ADC_VCC);

float readBatteryVoltage() {
    // ESP.getVcc() returns internal VCC in mV
    float voltage = ESP.getVcc() / 1000.0;
    return voltage;
}

int batteryPercentage(float voltage) {
    int pct = (int)(((voltage - BATTERY_V_MIN) / (BATTERY_V_MAX - BATTERY_V_MIN)) * 100.0);
    if (pct > 100) pct = 100;
    if (pct < 0) pct = 0;
    return pct;
}
