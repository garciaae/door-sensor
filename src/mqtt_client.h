#pragma once

#include <PubSubClient.h>

bool mqttConnect(PubSubClient& client);
void publishDiscovery(PubSubClient& client);
void publishState(PubSubClient& client, bool doorOpen, int batteryPct, float voltage, int rssi, uint32_t bootCount);
