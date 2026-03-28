# Door Sensor - WiFi (NodeMCU + MC-38)

Battery-powered WiFi door sensor using deep sleep to maximize battery life. Publishes door state (open/closed) and battery level to Home Assistant via MQTT auto-discovery.

## Shopping List

| Qty | Component | Description |
|-----|-----------|-------------|
| 1 | NodeMCU v2 (ESP-12E) | ESP8266 WiFi microcontroller |
| 1 | MC-38 | Magnetic reed switch sensor (door/window) |
| 1 | BreadVolt | Power supply with built-in battery |
| 2 | Dupont wire | To connect D0-RST and MC-38 |

## Wiring Diagram

```
NodeMCU
┌─────────────────────┐
│                      │
│  D0 ────────── RST   │  (deep sleep timer wake)
│                      │
│  D5 ─────┐          │
│          │          │
│  GND ────┤          │
│          │          │
└──────────┼──────────┘
           │
     ┌─────┴─────┐
     │   MC-38    │
     │ Wire 1: D5 │
     │ Wire 2: GND│
     └────────────┘

Power:
  BreadVolt 3.3V ──── 3V3 NodeMCU
  BreadVolt GND  ──── GND NodeMCU
  (or BreadVolt USB ──── NodeMCU micro-USB)
```

| From | To | Function |
|------|----|----------|
| D0 | RST | Deep sleep wake every 30s |
| MC-38 wire 1 | D5 (GPIO14) | Reed switch reading |
| MC-38 wire 2 | GND | Closes reed switch circuit |
| BreadVolt | 3V3/GND or USB | Power supply |

**Note:** Disconnect D0 from RST before uploading firmware.

## Setup

### 1. Credentials

Copy the example file and fill in your actual credentials:

```bash
cp credentials.ini.example credentials.ini
```

Edit `credentials.ini` with:
- WiFi SSID and password
- MQTT broker IP and credentials (Home Assistant)
- Static IP for the sensor

### 2. Build and Upload

Requires [PlatformIO](https://platformio.org/) (CLI or VSCode extension).

```bash
pio run -t upload
```

### 3. Home Assistant

Requirements:
- MQTT broker (Mosquitto) configured in Home Assistant
- MQTT Discovery enabled (on by default)

The device auto-registers in HA as:
- `binary_sensor.parking_door_31` - door state (open/closed)
- `sensor.door_parking31_battery` - battery percentage
- `sensor.door_parking31_voltage` - internal voltage

## How It Works

1. ESP8266 wakes from deep sleep every 30 seconds
2. Reads reed switch state (door open/closed)
3. Reads internal battery voltage
4. Connects to WiFi (with BSSID/channel cached in RTC memory for fast reconnect)
5. Publishes state via MQTT
6. Goes back to deep sleep

Deep sleep current draw is ~20uA, allowing several months of battery life.
