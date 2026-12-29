<h1 align="center">🔌 BrAiNPlug 1.6.9</h1>
<p align="center">
  <img src="https://img.shields.io/badge/WiFi-2ea44f?style=for-the-badge" alt="WiFi">
  <img src="https://img.shields.io/badge/Bluetooth_LE-0a66c2?style=for-the-badge" alt="Bluetooth LE">
  <img src="https://img.shields.io/badge/Zigbee-e5484d?style=for-the-badge" alt="Zigbee">
  <img src="https://img.shields.io/badge/MQTT-8a2be2?style=for-the-badge" alt="MQTT">
  <img src="https://img.shields.io/badge/Home_Assistant-18bcf2?style=for-the-badge" alt="Home Assistant">
</p>
<p align="center"><b>Smart plug firmware with brains, built on ESPHome</b><br>
ESP8266 / ESP8285 · ESP32 · ESP32-C6</p>

<p align="center">
  <a href="https://braineebug.github.io/BrAiNPlug/web/bpc.html">🎛️ BrAiNPlug-Control</a> ·
  <a href="https://braineebug.github.io/BrAiNPlug/web/builder.html">⛏ BrAiNPlug-Builder(TESTDONTUSE)</a> ·
  <a href="ADVANCED.md">📖 Advanced README</a>
</p>

## Features

- Plant Friendly Timers: Daily, Weekly (grid builder), Duration, Countdown
- ChildLock, power-on behavior (incl. Toggle), LED mode
- Power monitoring, TotalEnergy, software eFuse (on supported plugs)
- Web UI, Home Assistant, MQTT
- Bluetooth control with encrypted pairing (ESP32)
- Zigbee (ESP32-C6): works offline, clock from the Zigbee network

## Quick start

**One file per plug.** Everything else is pulled from GitHub.

1. Copy a config from [`devices/`](devices/) (or the example below) into ESPHome.
2. Change `device_name` / `friendly_name` (the hostname).
3. Add the secrets and install.

```yaml
substitutions:
  device_name: myplug
  friendly_name: myplug
  esp32_board: esp32dev
  esp32_variant: esp32
  relay_pin: GPIO13
  led_pin: GPIO2
  button_pin: GPIO4
  localdomain: ".local"
  ble_pin: !secret ble_key

packages:
  brainplug:
    url: https://github.com/BrAiNeeBug/BrAiNPlug
    ref: main
    refresh: 0s
    files:
      - base-brainplug-esp32.yaml

api:
  encryption:
    key: !secret myplug_encryption_key
  reboot_timeout: 0s
```

`secrets.yaml`:

```yaml
wifi_ssid: "YOUR_WIFI"
wifi_password: "YOUR_PASSWORD"
ap_password: "YOUR_FALLBACK_PASSWORD"
webgui_password: "YOUR_WEB_PASSWORD"
mqtt_username: "YOUR_MQTT_USER"
mqtt_password: "YOUR_MQTT_PASSWORD"
ble_key: "YOUR_BLE_KEY"              # ESP32 only
myplug_encryption_key: "BASE64_KEY"  # openssl rand -base64 32
```

Some configs in `devices/` use `!include`; for those, copy the listed base and power meter files too.

**Always verify the pinout before flashing.**

## Tested plugs

| Plug | Connectivity | First flash |
|---|---|---|
| S-20, BSD-33, GoKlug EU3S | WiFi | see [Advanced](ADVANCED.md) |
| NOUS A8T | WiFi, BLE | **serial only** |
| ALLNET ALL3079-S | WiFi, BLE, Zigbee | over the stock web UI ([Zigbee guide](ADVANCED.md#zigbee-on-the-allnet-all3079-s-esp32-c6)) |

## WiFi setup without rebuilding

After 5 minutes without WiFi the plug opens an access point. Connect to it and pick your network (`http://192.168.4.1`).

## License

BrAiNPub_OSO_FFA · (c) 2026 by BrAiNee
