#pragma once

#include <Arduino.h>

// --- Pin definitions ---
#define REED_PIN        14   // D5 (GPIO14) - MC-38 reed switch
#define BATTERY_PIN     A0   // ADC pin for battery voltage

// --- MQTT topics ---
#define MQTT_STATE_TOPIC        "door-sensor/parking-31/state"
#define MQTT_DISCOVERY_PREFIX   "homeassistant"
#define MQTT_DEVICE_ID          "door_parking31"

// --- Timing ---
#define HEARTBEAT_INTERVAL_US   30000000ULL    // 30 seconds
#define WIFI_TIMEOUT_MS         10000           // 10s WiFi connection timeout
#define MQTT_TIMEOUT_MS         5000            // 5s MQTT connection timeout

// --- Battery (ESP.getVcc() internal reading) ---
#define BATTERY_V_MAX           3.3    // NodeMCU regulated voltage (fully powered)
#define BATTERY_V_MIN           2.6    // Minimum operational voltage

// --- Discovery ---
#define DISCOVERY_INTERVAL_BOOTS 100   // Publish HA discovery every N boots

// --- RTC memory ---
#define RTC_MAGIC               0xDEADBEEF
