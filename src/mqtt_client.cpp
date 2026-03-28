#include "mqtt_client.h"
#include "config.h"
#include <ArduinoJson.h>

bool mqttConnect(PubSubClient& client) {
    client.setServer(MQTT_SERVER, MQTT_PORT);

    String clientId = "door-parking31-";
    clientId += String(ESP.getChipId(), HEX);

    unsigned long start = millis();
    while (!client.connected()) {
        if (client.connect(clientId.c_str(), MQTT_USER, MQTT_PASS)) {
            return true;
        }
        if (millis() - start > MQTT_TIMEOUT_MS) {
            return false;
        }
        delay(100);
    }
    return true;
}

void publishDiscovery(PubSubClient& client) {
    // Binary sensor: door open/closed
    {
        JsonDocument doc;
        doc["name"] = "Parking Door 31";
        doc["device_class"] = "door";
        doc["state_topic"] = MQTT_STATE_TOPIC;
        doc["value_template"] = "{{ value_json.state }}";
        doc["payload_on"] = "open";
        doc["payload_off"] = "closed";
        doc["unique_id"] = "door_parking31_state";
        doc["json_attributes_topic"] = MQTT_STATE_TOPIC;

        JsonObject device = doc["device"].to<JsonObject>();
        device["identifiers"][0] = MQTT_DEVICE_ID;
        device["name"] = "Door Sensor Parking 31";
        device["model"] = "NodeMCU + MC-38";
        device["manufacturer"] = "DIY";

        char buffer[512];
        serializeJson(doc, buffer);
        client.publish(
            MQTT_DISCOVERY_PREFIX "/binary_sensor/" MQTT_DEVICE_ID "/config",
            buffer, true
        );
    }

    // Sensor: battery percentage
    {
        JsonDocument doc;
        doc["name"] = "Parking Door 31 Battery";
        doc["device_class"] = "battery";
        doc["unit_of_measurement"] = "%";
        doc["state_topic"] = MQTT_STATE_TOPIC;
        doc["value_template"] = "{{ value_json.battery }}";
        doc["unique_id"] = "door_parking31_battery";

        JsonObject device = doc["device"].to<JsonObject>();
        device["identifiers"][0] = MQTT_DEVICE_ID;
        device["name"] = "Door Sensor Parking 31";

        char buffer[512];
        serializeJson(doc, buffer);
        client.publish(
            MQTT_DISCOVERY_PREFIX "/sensor/" MQTT_DEVICE_ID "_battery/config",
            buffer, true
        );
    }

    // Sensor: battery voltage
    {
        JsonDocument doc;
        doc["name"] = "Parking Door 31 Voltage";
        doc["device_class"] = "voltage";
        doc["unit_of_measurement"] = "V";
        doc["state_topic"] = MQTT_STATE_TOPIC;
        doc["value_template"] = "{{ value_json.voltage }}";
        doc["unique_id"] = "door_parking31_voltage";

        JsonObject device = doc["device"].to<JsonObject>();
        device["identifiers"][0] = MQTT_DEVICE_ID;
        device["name"] = "Door Sensor Parking 31";

        char buffer[512];
        serializeJson(doc, buffer);
        client.publish(
            MQTT_DISCOVERY_PREFIX "/sensor/" MQTT_DEVICE_ID "_voltage/config",
            buffer, true
        );
    }
}

void publishState(PubSubClient& client, bool doorOpen, int batteryPct, float voltage, int rssi, uint32_t bootCount) {
    JsonDocument doc;
    doc["state"] = doorOpen ? "open" : "closed";
    doc["battery"] = batteryPct;
    doc["voltage"] = serialized(String(voltage, 2));
    doc["rssi"] = rssi;
    doc["boot_count"] = bootCount;

    char buffer[256];
    serializeJson(doc, buffer);
    client.publish(MQTT_STATE_TOPIC, buffer, true);
}
