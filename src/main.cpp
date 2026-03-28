#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include "config.h"
#include "wifi_manager.h"
#include "mqtt_client.h"
#include "battery.h"

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

void enterDeepSleep() {
    wifiDisconnect();
    ESP.deepSleep(HEARTBEAT_INTERVAL_US, WAKE_RF_DEFAULT);
}

void setup() {
    Serial.begin(115200);
    Serial.println();
    Serial.println(F("Door sensor waking up..."));

    // 1. Read door state
    pinMode(REED_PIN, INPUT_PULLUP);
    delay(10);  // Let the pin settle
    bool doorOpen = digitalRead(REED_PIN) == HIGH;  // NC to GND: LOW=closed, HIGH=open
    Serial.printf("Door: %s\n", doorOpen ? "OPEN" : "CLOSED");

    // 2. Read battery voltage
    float voltage = readBatteryVoltage();
    int batteryPct = batteryPercentage(voltage);
    Serial.printf("Battery: %.2fV (%d%%)\n", voltage, batteryPct);

    // 3. Connect WiFi
    unsigned long wifiStart = millis();
    if (!wifiConnect()) {
        Serial.println(F("WiFi connection failed, going to sleep"));
        enterDeepSleep();
        return;
    }
    Serial.printf("WiFi connected in %lums, IP: %s\n",
                  millis() - wifiStart,
                  WiFi.localIP().toString().c_str());

    int rssi = WiFi.RSSI();
    RtcData& rtc = getRtcData();

    // 4. Connect MQTT
    if (!mqttConnect(mqtt)) {
        Serial.println(F("MQTT connection failed, going to sleep"));
        enterDeepSleep();
        return;
    }
    Serial.println(F("MQTT connected"));

    // 5. Publish HA discovery (every N boots)
    if (rtc.bootCount % DISCOVERY_INTERVAL_BOOTS == 1) {
        publishDiscovery(mqtt);
        Serial.println(F("Discovery published"));
    }

    // 6. Publish state
    publishState(mqtt, doorOpen, batteryPct, voltage, rssi, rtc.bootCount);
    Serial.println(F("State published"));

    // 7. Wait for MQTT to flush
    mqtt.loop();
    delay(100);
    mqtt.disconnect();

    Serial.printf("Total awake time: %lums\n", millis());

    // 8. Deep sleep
    enterDeepSleep();
}

void loop() {
    // Never reached - ESP enters deep sleep in setup()
}
