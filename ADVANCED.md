<p align="center"><a href="README.md">⬅️ Short README</a></p>

<h1 align="center">🔌 BrAiNPlug 1.6.9</h1>

<p align="center">
  <b>Smart plug firmware with brains, built on ESPHome</b>
</p>

<p align="center">
  <a href="https://esphome.io"><img src="https://img.shields.io/badge/ESPHome-compatible-blue?style=flat-square" alt="ESPHome"></a>
  <a href="https://www.espressif.com/"><img src="https://img.shields.io/badge/platform-ESP8266_%2F_ESP32_%2F_ESP32--C6-orange?style=flat-square" alt="Platform"></a>
  <a href="https://bk-net.tk"><img src="https://img.shields.io/badge/license-BrAiNPub__OSO__FFA-green?style=flat-square" alt="License"></a>
</p>

<p align="center">
  <a href="https://braineebug.github.io/BrAiNPlug/web/bpc.html">🎛️ BrAiNPlug-Control</a> ·
  <a href="#features">✨ Features</a> ·
  <a href="#supported-devices">📦 Devices</a> ·
  <a href="#zigbee-on-the-allnet-all3079-s-esp32-c6">🐝 Zigbee</a> ·
  <a href="#installation">🚀 Installation</a>
</p>

---

ESPHome based smart plug firmware for **ESP8266 / ESP8285 and ESP32**.

(self maintained repo no releases! Newest Version always in "main")

BrAiNPlug adds advanced timer handling, power recovery behavior, persistent runtime tracking and optional power monitoring to compatible smart plugs.

The firmware is designed to work with Home Assistant through ESPHome and provides a local web interface. Since **v1.6.0**, MQTT control is available on ESP8266 / ESP8285 and ESP32, while direct browser control over **Bluetooth Low Energy (BLE)** is available on ESP32. Since **v1.6.5**, **Zigbee** is available on the ESP32-C6, running alongside WiFi and BLE.

**🔗 [BrAiNPlug-Control](https://braineebug.github.io/BrAiNPlug/web/bpc.html)**  
Control your Plug directly through **BLE or MQTT**, or paint your weekly ON/OFF schedule on a grid.

---

# Features

- ESPHome based firmware
- ESP8266 / ESP8285 / ESP32 support
- Low-Power Consumption your Plug stays C☻☻L
- Persistent relay state handling
- Power recovery modes
- Daily timer modes
- Weekly timer modes
- Duration timer with ON/OFF cycle times
- One-shot Countdown timer (ON in / OFF in)
- One single `TimerConf` field for all timer configurations
- Web based Weekly Schedule Builder
- Timer enable/disable
- ChildLock
- Runtime counter with power-loss handling
- Optional HLW8012 / BL0937 power monitoring
- Persistent `TotalEnergy` tracking
- `ResetTotalEnergy` button
- WiFi diagnostics (SSID, IP, signal strength)
- Local ESPHome web interface
- OTA firmware updates
- MQTT control and state publishing
- Browser-based MQTT control through BrAiNPlug-Control
- Tasmota smart plug support (relay, power monitoring, timers) via MQTT in BrAiNPlug-Control
- Direct browser-based BLE control on ESP32
- BLE authentication using HMAC-SHA256 challenge/response
- Encrypted BLE link with button-confirmed pairing (bonding)
- Optional BLE enable/disable switch on ESP32
- Zigbee on ESP32-C6 (tested with ZHA), together with WiFi and BLE
- `Zigbee` and `WiFi` switches, clock from the Zigbee network while WiFi is off
- ZHA *Identify* button blinks the plug blue/red

---

# Repository Structure

The firmware is split into reusable ESPHome packages:

```text
BrAiNPlug/
├── README.md
├── base-brainplug.yaml
├── base-brainplug-esp32.yaml
├── pwrmeter-brainplug.yaml
├── pwrmeter-brainplug-esp8266.yaml
├── pwrmeter-bl0942-brainplug.yaml
├── zigbee-brainplug.yaml
├── brainplug_components/
│   ├── ble_auth/
│   └── zigbee/
├── devices/
└── web/bpc.html
```

### `base-brainplug.yaml`

Main firmware package for **ESP8266 / ESP8285** devices.

### `base-brainplug-esp32.yaml`

Main firmware package for **ESP32** devices.

### `pwrmeter-brainplug.yaml`

Power-meter package for **HLW8012 / BL0937** on ESP32 (includes the BLE measurement values).

### `pwrmeter-brainplug-esp8266.yaml`

The same package for ESP8266 / ESP8285, without BLE.

### `pwrmeter-bl0942-brainplug.yaml`

Power-meter package for the **BL0942** (UART), used by the ALL3079-S.

### `zigbee-brainplug.yaml`

Zigbee package for **ESP32-C6 / H2**, loaded on top of the ESP32 base package.

### `devices/`

Device configurations with pin and calibration values, plus `brainplug-configs.nfo`.

### `brainplug_components/`

`ble_auth` provides the HMAC-SHA256 challenge/response authentication. `zigbee` is the ESPHome Zigbee component with BrAiNPlug changes.

### `web/bpc.html`

BrAiNPlug-Control web application. It supports both Web Bluetooth and MQTT connections.

---

# Supported Devices

Currently configured/tested devices include:

- S-20 (WLAN)
- BSD-33 (WLAN)
- GoKlug EU3S (WLAN)
- NOUS A8T (WLAN/Bluetooth)
- ALLNET ALL3079-S (ESP32-C6, BL0942) (WLAN/Bluetooth/Zigbee)

The A8T & ALL3079 configuration uses the ESP32 base package.

### First flash (from stock / Tasmota firmware)

| Device | First flash |
|---|---|
| NOUS A8T | **Serial required** (open the case, flash the factory image). OTA from Tasmota can brick the plug. |
| ALLNET ALL3079-S | **No serial needed.** Upload the preinstaller in the ALLNET web UI, see [Zigbee on the ALLNET ALL3079-S](#zigbee-on-the-allnet-all3079-s-esp32-c6). |

After the first flash both plugs can be updated over the air.

Additional ESPHome-based smart plugs can be supported by creating a device-specific configuration with the correct GPIO assignments and, if applicable, power-meter calibration values.

**Always verify the hardware pinout before flashing.**

---

# Hardware Configuration

BrAiNPlug uses a modular ESPHome configuration.

A device configuration defines the hardware-specific substitutions and includes the appropriate base package.

The current repository uses two different base packages:

```yaml
# ESP8266 / ESP8285
packages:
  base: !include base-brainplug.yaml
```

or:

```yaml
# ESP32
packages:
  base: !include base-brainplug-esp32.yaml
```

If the device has a power meter:

```yaml
packages:
  base: !include base-brainplug.yaml
  power: !include pwrmeter-brainplug.yaml
```

For ESP32:

```yaml
packages:
  base: !include base-brainplug-esp32.yaml
  power: !include pwrmeter-brainplug.yaml
```

---

# Example: ESP8266 / ESP8285

Example based on the BSD-33 configuration:

```yaml
substitutions:
  device_name: bsd33
  friendly_name: bsd33
  board_type: esp8285

  relay_pin: GPIO14
  led_pin: GPIO13
  button_pin: GPIO3

  sel_pin: GPIO12
  cf_pin: GPIO4
  cf1_pin: GPIO5

  voltage_divider: "1534"
  current_resistor: "0.000994"
  power_multiply: "1.288"

  localdomain: ".local"

packages:
  base: !include base-brainplug.yaml
  power: !include pwrmeter-brainplug.yaml

api:
  encryption:
    key: !secret bsd33__encryption_key
  reboot_timeout: 0s
```

---

# Example: ESP32

Example based on the NOUS A8T configuration:

```yaml
substitutions:
  device_name: nousa8t1
  friendly_name: nousa8t1
  esp32_board: esp32dev

  relay_pin: GPIO13
  led_pin: GPIO02
  button_pin: GPIO04

  sel_pin: GPIO14
  cf_pin: GPIO27
  cf1_pin: GPIO26

  voltage_divider: "1514"
  current_resistor: "0.001271"
  power_multiply: "1.310"

  localdomain: ".local"

packages:
  base: !include base-brainplug-esp32.yaml
  power: !include pwrmeter-brainplug.yaml

api:
  encryption:
    key: !secret nous_a8t__encryption_key
  reboot_timeout: 0s
```

The exact GPIO assignments and calibration values depend on the hardware.

---

# Important Substitutions

The following values are normally device-specific:

```yaml
device_name:
friendly_name:
board_type:       # ESP8266 / ESP8285
esp32_board:      # ESP32
relay_pin:
led_pin:
button_pin:
localdomain:
```

For power-meter devices additionally:

```yaml
sel_pin:
cf_pin:
cf1_pin:
voltage_divider:
current_resistor:
power_multiply:
```

`localdomain` needs the leading dot:

```yaml
localdomain: ".local"
```

or for another local DNS suffix:

```yaml
localdomain: ".bk-net"
```

---

# v1.6.0 Connectivity: MQTT + BLE

Version **1.6.0** adds two new control paths to BrAiNPlug:

- **MQTT**: available for ESP8266 / ESP8285 and ESP32.
- **BLE**: available on ESP32 and designed for direct browser control through Web Bluetooth.
- **BrAiNPlug-Control** can use either transport without changing the plug firmware.

The normal ESPHome API and local web interface remain available as before. MQTT is an additional control and state interface, not a replacement for ESPHome.

## MQTT

MQTT is configured directly in the BrAiNPlug base packages. The broker is selected with the `mqttbroker` substitution and credentials are read from `secrets.yaml`.

Example:

```yaml
substitutions:
  device_name: brainplug
  mqttbroker: "homeassistant.local"

mqtt:
  broker: ${mqttbroker}
  username: !secret mqtt_username
  password: !secret mqtt_password
  topic_prefix: ${device_name}
```

The default topic prefix is the device name. BrAiNPlug-Control uses the following ESPHome MQTT topic layout:

```text
<topic_prefix>/<domain>/<object_id>/state
<topic_prefix>/<domain>/<object_id>/command
```

### MQTT state / command topics

| Function | Domain | Object ID | State | Command |
|---|---|---|---|---|
| Relay | `switch` | `switch` | `ON` / `OFF` | `ON` / `OFF` |
| ChildLock | `switch` | `childlock` | `ON` / `OFF` | `ON` / `OFF` |
| PowerONMode | `select` | `poweronmode` | text | text |
| TimerMode | `select` | `timermode` | text | text |
| TimerConf | `text` | `timerconf` | text | text |
| Power | `sensor` | `power` | numeric | - |
| Voltage | `sensor` | `voltage` | numeric | - |
| Current | `sensor` | `current` | numeric | - |
| TotalEnergy | `sensor` | `totalenergy` | numeric | - |
| ActualDuration | `text_sensor` | `actualduration` | text | - |
| WiFiSignal | `sensor` | `wifisignal` | numeric | - |
| TimerStatus | `text_sensor` | `timerstatus` | text | - |

For example, with `device_name: brainplug`:

```text
brainplug/switch/switch/state
brainplug/switch/switch/command
brainplug/sensor/power/state
brainplug/select/timermode/state
brainplug/select/timermode/command
brainplug/text/timerconf/state
brainplug/text/timerconf/command
```

BrAiNPlug-Control connects to an MQTT broker over a browser-supported WebSocket MQTT URL such as `ws://homeassistant.local:9001` or `wss://...`, then subscribes to the state topics and publishes commands to the matching command topics.

**Important:** browser MQTT control requires an MQTT broker with WebSocket support enabled. A normal MQTT TCP listener such as port `1883` cannot be used directly by a browser.

## Bluetooth Low Energy (ESP32)

The ESP32 base package includes an optional custom BLE GATT service. BLE is **off by default** and can be enabled with the `Bluetooth` switch. This keeps the BLE stack disabled when it is not needed.

The service UUID is:

```text
a36c6568-2877-466d-ad19-bdbf301199a8
```

BrAiNPlug-Control uses the browser's **Web Bluetooth API** to connect directly to the ESP32. No MQTT broker, Home Assistant connection, or native control app is required for BLE control.

### BLE encryption and pairing

Since **v1.6.5** the BLE link is encrypted (LE Secure Connections with bonding). Requires **ESPHome 2026.11.0** or newer.

First connection of a new phone or PC:

1. Turn on the `Bluetooth` switch and connect with BrAiNPlug-Control.
2. Confirm the pairing request on your phone / PC.
3. The LED blinks: press the plug button within 30 seconds. This press only confirms the pairing, it does not switch the relay.

Bonded devices do not need to pair again. If a connection keeps failing, for example after the plug's flash was erased, remove the plug in the Bluetooth settings of your phone / PC and pair again.

The pairing code is only printed in the plug log and is not compared by the user, so a man-in-the-middle attack during the pairing moment is theoretically possible. The BLE key below is still required after pairing.

### BLE authentication

BLE control is protected by a challenge/response authentication scheme:

1. The plug generates a fresh 16-byte nonce when a BLE client connects.
2. BrAiNPlug-Control calculates an **HMAC-SHA256** response using the configured `ble_pin`.
3. The response is verified by the ESP32.
4. Only an authenticated client can read or write the protected characteristics.
5. Failed authentication attempts use increasing delays, up to a 60-second delay.
6. The nonce is replaced after an authentication attempt.

The BLE key must be at least **12 characters** when using BrAiNPlug-Control.

Example secret:

```yaml
ble_pin: "YOUR_LONG_RANDOM_BLE_KEY"
```

Do not reuse a weak or publicly shared key.

### BLE-controlled functions

The BLE interface exposes the main control and status functions used by BrAiNPlug-Control:

- Relay
- ChildLock
- PowerONMode
- TimerMode
- TimerConf
- Power
- Voltage
- Current
- TotalEnergy
- ActualDuration
- WiFi signal strength
- TimerStatus

Relay, ChildLock, PowerONMode, TimerMode and TimerConf are writable after authentication. The status and power-monitoring characteristics are readable, with notifications used where appropriate.

### Browser requirements

Web Bluetooth support is required for BLE control. BrAiNPlug-Control currently expects a browser with Web Bluetooth support such as **Chrome or Edge on desktop, or Chrome on Android**.

## BrAiNPlug-Control

The control application is available here:

**[BrAiNPlug-Control](https://braineebug.github.io/BrAiNPlug/web/bpc.html)**

It supports:

- Bluetooth / Web Bluetooth connection
- MQTT connection
- BrAiNPlug (ESPHome) and Tasmota devices, selectable per MQTT plug
- Saved plug profiles
- MQTT broker settings
- Quick Connect without saving
- Relay control
- ChildLock control
- PowerONMode selection
- Daily / Weekly / Duration / Countdown timer configuration
- Live timer status
- Power, voltage, current and energy display
- ActualDuration and WiFi signal display

For MQTT connections, enter the plug's `topic_prefix` and a broker URL with WebSocket support. For BLE connections, enter the BLE key and select the plug from the browser Bluetooth chooser.

### Tasmota support (MQTT)

BrAiNPlug-Control can also control regular **Tasmota** smart plugs over MQTT, alongside BrAiNPlug devices, in the same saved plug list. Select **Tasmota** as the device type when adding an MQTT plug, and enter the Tasmota device's `Topic` (default `FullTopic` layout `%prefix%/%topic%/` assumed).

Used topics:

```text
cmnd/<topic>/POWER
cmnd/<topic>/Timer1 ... Timer16
stat/<topic>/POWER
stat/<topic>/RESULT
tele/<topic>/STATE
tele/<topic>/SENSOR
```

**Timer handling:** Tasmota's own timer editor is not used. Instead, the Weekly/Daily schedule is built the same way as for BrAiNPlug (grid or Daily start/end fields), and on **Set** it's translated into Tasmota's native `Timer1`–`Timer16` JSON commands (two slots per ON/OFF window, up to 16 slots total). Any unused slots are explicitly disarmed, so no leftover Tasmota-side timers stay active. On connect, all 16 slots are queried back and reconstructed into the Weekly grid or Daily fields; a schedule where every day of the week has the exact same single ON/OFF window is recognized and shown as Daily automatically.

Not supported for Tasmota devices (no equivalent over the standard Tasmota MQTT topic set):

- ChildLock
- PowerONMode
- Duration timer mode (Tasmota timers are clock-time events, not repeating ON/OFF intervals)
- Countdown timer mode

A link to a small Tasmota firmware update helper is shown once "Tasmota" is selected as the device type:

**[TMUP – Tasmota MQTT Update](https://braineebug.github.io/TMUP/tmup.html)**

---
# Zigbee on the ALLNET ALL3079-S (ESP32-C6)

Tested and working with **ZHA**, with WiFi, Bluetooth and Zigbee connected at the same time. Zigbee2MQTT is untested. Requires **ESPHome 2026.12.x**.

The plug keeps all BrAiNPlug features and gets two extra switches, `Zigbee` and `WiFi`. The WiFi access point / captive portal stays available. It opens after 5 minutes without a WiFi connection (also if the router fails at runtime), never while the `WiFi` switch is off. Zigbee keeps running, but packets can get lost while the access point is active.

## 1. Stock firmware -> preinstaller

Build `devices/all3079s_preinstaller.yaml`, download the OTA binary and upload it in the ALLNET web UI. No need to open the case. The preinstaller already sets `flash_size: 8MB` and `allow_partition_access: true`.

Changing the partition table later from any other firmware needs this in the device YAML first (normal OTA), and only for that step:

```yaml
ota:
  - platform: esphome
    allow_partition_access: true
```

From here, install `devices/all3079s.yaml` (without Zigbee, normal OTA, done) **or** continue below for Zigbee.

## 2. Prepare the Windows PC (once)

The partition table update needs the command line.

1. Install **Python Install Manager** (Microsoft Store).
2. Install **Git for Windows** (git-scm.com).
3. Only if the install asks for C++ build tools: **Desktop development with C++**.
4. Create `C:\esp` and copy `devices/all3079s-zigbee.yaml` and your `secrets.yaml` into it. This config needs the secrets `ble_key` and `all3079s_encryption_key` besides the WiFi and web ones.
5. Open PowerShell in that folder:

```
py install 3.13
py -3.13 -m pip install esphome==2026.12.2
```

The first compile downloads the toolchain and takes a long time.

## 3. Flash Zigbee

Write down timers, eFuse setting and TotalEnergy first: stored settings can get lost.

```
py -3.13 -m esphome compile all3079s-zigbee.yaml
```

The printed partition table must contain `zb_fct`. Then, one after the other:

```
py -3.13 -m esphome upload --partition-table --device <IP> all3079s-zigbee.yaml
py -3.13 -m esphome upload --device <IP> all3079s-zigbee.yaml
```

**Warning:** losing power during the partition table update can brick the plug (serial flashing needed). The relay may switch off during reboots. Stop if the first command reports an error.


- Partition table (Before): DO NOT START ZIGBEE IN THIS STATE
- nvs 1 2 0x00009000 0x00005000
- otadata 1 0 0x0000E000 0x00002000
- app0 0 16 0x00010000 0x00330000
- app1 0 17 0x00340000 0x00330000
- spiffs 1 130 0x00670000 0x00180000
- coredump 1 3 0x007F0000 0x00010000
- 
- Partition table (After): NOW YOU CAN START ZIGBEE
- otadata      1    0        0x00009000 0x00002000
- phy_init     1    1        0x0000B000 0x00001000
- app0         0    16       0x00010000 0x003B0000
- app1         0    17       0x003C0000 0x003B0000
- nvs          1    2        0x00770000 0x00070000
- zb_fct       1    129      0x007E0000 0x00001000

## 4. Pairing

- The log must show the new partition table with `zb_fct` (no `spiffs`). **Do not turn Zigbee on before that.**
- Enable permit join in ZHA, then turn on the `Zigbee` switch. The plug reboots and turns WiFi off.
- The blue LED blinks while the plug is searching for a network.
- After an update that adds the start-up or time features, use **Reconfigure** in ZHA (or pair again).
- To pair again (or with another network), press `ResetZigbee` in the web UI and enable permit join. `ResetBLEBonds` (ESP32) removes all Bluetooth pairings; remove the plug on the phone too.
- Turn WiFi on again any time with the `WiFi` switch, or hold the button 5-15 s (the relay toggles once on press).

## What you get over Zigbee

| Type | Entities |
|---|---|
| Switches | Relay, ChildLock, Bluetooth, Zigbee, WiFi |
| Sensors | Power, Current, Voltage, TotalEnergy, WiFiSignal |
| Select | Start-up behavior (= `PowerONMode`) |
| Button | Identify |

`LEDMode`, TimerMode, TimerConf, eFuse settings, the text sensors and the `Restart` / `ResetTotalEnergy` buttons are **not** available over Zigbee. Use the web interface, the ESPHome integration or BLE for those.

- **State sync:** switch states are sent on every change, after every boot or rejoin and every 5 minutes. A command blocked by `ChildLock` is reverted in ZHA.
- **Start-up behavior:** `PreviousValue`, `On`, `Off` and `Toggle` map to `Last State`, `Always ON`, `Always OFF` and `Toggle`. Changes made in the web UI or BLE are reported to ZHA.
- **Zigbee switch:** cannot be turned off while WiFi is off, so the plug stays reachable over the network. Turning WiFi off while Zigbee is already off is allowed (BLE and button only).
- **Identify:** the plug blinks blue/red for 15 seconds.
- **WiFiSignal** shows `0` while WiFi is off (`off` in BrAiNPlug-Control).
- **eFuse:** the 10 A limit of this plug is always enforced.

## WiFi, time sync and router mode

While the `WiFi` switch is off, the clock is set from the **Zigbee network** (Time cluster, normally provided by the coordinator). It is requested every 10 s until the first answer, then once a minute. The last received time is shown in the web UI as `ZigbeeTime`.

WiFi is only woken up as a fallback, if a clock based timer (not `OFF` or `Countdown`) is active and no time arrived for `time_fallback_min` minutes (default `60`, 2 minutes after boot). Retries happen every 10 minutes.

While WiFi is on, SNTP has priority.

WiFi, BLE and Zigbee share one 2.4 GHz radio. With `zigbee_router: "true"` (default) Zigbee packets can get lost while WiFi is on. If devices routing through the plug drop out, turn WiFi off or set `zigbee_router: "false"` (end device).

## Energy dashboard

ZHA reports `TotalEnergy` without an energy device class. For the Home Assistant energy dashboard, create a helper (**Template → Sensor**):

- State: `{{ states('sensor.YOUR_PLUG_TOTALENERGY') }}`
- Unit `kWh`, device class `energy`, state class `total_increasing`

## After firmware updates

If an update adds or removes Zigbee entities, delete the device in ZHA and pair it again. ZHA keeps the old entities otherwise.

---

# Installation

## Requirements

You need:

- ESPHome installed, or the ESPHome Add-on inside Home Assistant
- A compatible ESP8266 / ESP8285 / ESP32 smart plug
- USB/serial access for the first flash when the device does not already have an OTA-capable firmware

Clone the repository:

```bash
git clone https://github.com/BrAiNeeBug/BrAiNPlug.git
cd BrAiNPlug
```

Create or update your `secrets.yaml`:

```yaml
wifi_ssid: "YOUR_WIFI"
wifi_password: "YOUR_PASSWORD"

ota_password: "YOUR_OTA_PASSWORD"

ap_password: "YOUR_FALLBACK_PASSWORD"

webgui_password: "YOUR_WEB_PASSWORD"

mqtt_username: "YOUR_MQTT_USERNAME"
mqtt_password: "YOUR_MQTT_PASSWORD"

# ESP32 BLE authentication key
ble_pin: "YOUR_BLE_KEY"
```

---

# Creating a Device Configuration

The device-specific YAML contains:

1. Hardware substitutions
2. The correct BrAiNPlug base package
3. The optional power-meter package
4. The ESPHome API configuration

Ready-made configurations are available in:

```text
brainplug-configs.nfo
```

Copy the matching configuration into a new YAML file and adjust the values for your hardware.

---

# Home Assistant ESPHome Add-on

This is the recommended way for Home Assistant users.

1. Open the **ESPHome** dashboard.
2. Create a new device.
3. Select the correct ESP8266 or ESP32 board.
4. Open the generated YAML.
5. Replace it with the appropriate BrAiNPlug device configuration.
6. Make sure the required secrets are available.
7. Compile and install the firmware.

If the device already runs ESPHome or another OTA-capable firmware, the firmware can normally be installed wirelessly.

---

# ESPHome CLI

For command-line installations:

```bash
esphome compile bsd33.yaml
esphome run bsd33.yaml
```

Replace `bsd33.yaml` with your actual device configuration.

---

# Flashing from Tasmota

If the smart plug already runs Tasmota and supports OTA firmware upload, a serial connection is normally not required for ESP82x!
On ESP32 you HAVE to use a serial connection with Factory-Image otherwise you will brik the Plug and following OTA-Updates!

Compile the BrAiNPlug firmware:

```bash
esphome compile bsd33.yaml
```

Then upload the generated `.bin` file through the Tasmota web interface:

```text
Firmware Upgrade -> Upload
```

The exact procedure depends on the Tasmota version and device.

---

# Power Meter

BrAiNPlug supports optional power measurement using an HLW8012 / BL0937 compatible measurement circuit.

Power monitoring is separated into:

```text
pwrmeter-brainplug.yaml
```

Enable it by adding:

```yaml
packages:
  base: !include base-brainplug.yaml
  power: !include pwrmeter-brainplug.yaml
```

For ESP32:

```yaml
packages:
  base: !include base-brainplug-esp32.yaml
  power: !include pwrmeter-brainplug.yaml
```

The required GPIO pins and calibration values must be defined by the device configuration.

---

# Power Meter Calibration

The following values are hardware-specific:

```yaml
voltage_divider: "2050"
current_resistor: "0.00121"
power_multiply: "1.0"
```

Typical calibration procedure:

1. Connect a known load.
2. Compare the displayed voltage/current/power with a reliable reference meter.
3. Adjust `voltage_divider` for voltage accuracy.
4. Adjust `current_resistor` for current accuracy.
5. Adjust `power_multiply` for final power fine-tuning.
6. Repeat until the readings match.

`power_multiply` is an additional linear correction factor.

For example:

```yaml
power_multiply: "1.05"
```

adds approximately 5% to the calculated power value.

Incorrect calibration can result in incorrect power and energy measurements.

---

# Available Power Sensors

When the power-meter package is enabled:

### Voltage

Displays the current mains voltage.

```text
230.5 V
```

### Current

Displays the current load.

```text
3.15 A
```

### Power

Displays the current power consumption.

```text
725 W
```

### TotalEnergy

Displays accumulated energy consumption in kWh.

```text
12.450 kWh
```

`TotalEnergy` is stored persistently.

A `ResetTotalEnergy` button is available to reset the accumulated value.

---

# Configuration

## PowerONMode

Controls the relay state after boot/reboot.

### Last State

Restores the previously stored relay state.

### Always ON

Turns the relay on after boot.

### Always OFF

Turns the relay off after boot.

### Toggle

Switches to the opposite of the previous relay state on every boot, including software reboots.

## LEDMode

Web UI / ESPHome API only: `On when ON` (default), `On when OFF` or `Off`. Status blinking is not affected.

---

# ChildLock

`ChildLock` blocks manual relay switching while enabled.

When `ChildLock` is ON:

- The physical button is ignored.
- The Home Assistant switch cannot manually change the relay.
- The web interface switch cannot manually change the relay.

The timer is **not** blocked by ChildLock.

Power-recovery behavior is also not blocked.

This makes ChildLock useful when the timer should have exclusive control over the relay.

---

# Timer System

BrAiNPlug now uses **one single configuration field**:

```text
TimerConf
```

The selected `TimerMode` determines how this field is interpreted.

There are seven available modes:

```text
OFF
Daily
DailySingle
Weekly
WeeklySingle
Duration
Countdown
```

The timer configuration is therefore no longer split into separate `TurnOnTime`, `TurnOffTime` and `WeeklySchedule` fields.

---

# TimerConf

`TimerConf` is one text field.

The required format depends on the selected `TimerMode`.

| TimerMode | TimerConf format |
|---|---|
| `OFF` | ignored |
| `Daily` | `HH:MM:SS-HH:MM:SS` |
| `DailySingle` | `HH:MM:SS-HH:MM:SS` |
| `Weekly` | `HHMM-HHMM:Days;...` |
| `WeeklySingle` | `HHMM-HHMM:Days;...` |
| `Duration` | `HH:MM:SS/HH:MM:SS` |
| `Countdown` | `HH:MM:SS/HH:MM:SS` |

---

# OFF

Timer functionality is disabled.

The relay can be controlled manually through the button, Home Assistant or the web interface, subject to ChildLock.

---

# Daily

`Daily` continuously evaluates the current time and enforces the configured relay state.

Example:

```text
TimerMode: Daily
TimerConf: 06:00:00-22:00:00
```

Result:

```text
06:00:00 -> ON
22:00:00 -> OFF
```

After a reboot during the active period, the relay is brought back to the correct state.

This is useful when the device loses power while a timer period is active.

For timer-only operation, combine `Daily` with `ChildLock`.

---

# DailySingle

`DailySingle` switches the relay at the configured ON and OFF times.

Example:

```text
TimerMode: DailySingle
TimerConf: 06:00:00-22:00:00
```

Result:

```text
06:00 -> ON
22:00 -> OFF
```

Unlike `Daily`, the relay is not continuously forced to the calculated state between the trigger times.

---

# Weekly

`Weekly` uses the same `TimerConf` field for a weekly schedule.

Format:

```text
HHMM-HHMM:Days;HHMM-HHMM:Days;...
```

Example:

```text
0600-0800:MoTuWeThFr;1800-2200:SaSu;1200-1230:We
```

The day tokens are:

```text
Su Mo Tu We Th Fr Sa
```

No separator is required between day tokens.

Example:

```text
0600-0800:MoTuWeThFr
```

means:

```text
Monday    06:00-08:00
Tuesday   06:00-08:00
Wednesday 06:00-08:00
Thursday  06:00-08:00
Friday    06:00-08:00
```

`Weekly` continuously enforces the ON/OFF state for matching schedule entries.

The schedule survives a reboot during an active time slot.

---

# WeeklySingle

`WeeklySingle` uses exactly the same `TimerConf` format as `Weekly`.

Example:

```text
TimerMode: WeeklySingle
TimerConf: 0600-0800:MoTuWeThFr;1800-2200:SaSu
```

The relay receives an ON trigger at the start of a matching slot and an OFF trigger at the end.

Between these trigger points the timer does not continuously enforce the relay state.

This allows manual switching between scheduled events.

---

# Duration

`Duration` uses the same single `TimerConf` field but interprets it as an ON/OFF cycle:

```text
HH:MM:SS/HH:MM:SS
```

The first value is the ON duration.

The second value is the OFF duration.

Example:

```text
TimerMode: Duration
TimerConf: 00:00:10/00:00:05
```

Result:

```text
10 seconds ON
5 seconds OFF
10 seconds ON
5 seconds OFF
...
```

Duration mode is evaluated with 1-second resolution.

This allows short ON/OFF cycles that are not possible with the normal daily/weekly timer modes.

---

# Countdown

`Countdown` switches the relay once after a delay. `TimerConf` holds the two delays:

```text
HH:MM:SS/HH:MM:SS
ON in    OFF in
```

`00:00:00` means unused. Both delays are counted from the start of the countdown.

| TimerConf | Result |
|---|---|
| `00:00:10/00:00:00` | ON in 10 seconds |
| `00:00:00/00:00:10` | OFF in 10 seconds |
| `00:00:10/00:01:00` | ON after 10 seconds, OFF 60 seconds after start |

**Start:** in BrAiNPlug-Control open the `Countdown` tab and press **Start Countdown**. In Home Assistant or the web interface, the countdown starts when `Countdown` is selected or `TimerConf` is set while it is selected. Selecting the mode starts right away with the current `TimerConf`.

- When both actions are done, `TimerMode` returns to `OFF`.
- Selecting `OFF` or another mode cancels the countdown, and so does a reboot.
- Setting `TimerConf` again restarts it.
- No time sync is needed.
- ChildLock does not block it.
- `Timer0NDuration` / `TimerOFFDuration` show the remaining time (updated every 5 seconds).

---

# Weekly Schedule Builder

The easiest way to create a weekly schedule is the:

**[Weekly Schedule Builder](https://braineebug.github.io/BrAiNPlug/web/bpc.html)**

The builder generates a `TimerConf` string suitable for:

```text
Weekly
```

or:

```text
WeeklySingle
```

Example output:

```text
0600-0800:MoTuWeThFr;1800-2200:SaSu
```

Copy the generated string into the `TimerConf` field.

---

# Runtime Tracking

The sensor:

```text
ActualDuration
```

shows how long the relay has been in its current state.

Example:

```text
2h 15m
```

The runtime timestamp is stored persistently.

Relay state changes are immediately synchronized to preference storage to reduce the chance of losing the last change during an unexpected power loss.

The ESP8266 implementation additionally uses RTC memory for runtime recovery.

On a complete power loss, `ActualDuration` reports:

```text
PwrLoss
```

until a new valid relay-state timestamp is available.

---

# Sensors

## SystemClock

Displays the current ESP time.

Example:

```text
18:25:10
```

A valid SNTP time source is required for timer operation (except `Countdown`).

---

## ActualDuration

Displays the runtime of the current relay state.

Example:

```text
2h 15m
```

After a detected power loss:

```text
PwrLoss
```

---

## Timer0NDuration

Displays the calculated ON duration.

For `Daily` / `DailySingle`, it is calculated from the daily `TimerConf`.

For `Duration`, it displays the configured ON duration.

For `Countdown`, it displays the time left until ON (`--` if nothing is pending).

Examples:

```text
16.0h
```

or:

```text
10s
```

---

## TimerOFFDuration

Displays the calculated OFF duration.

For `Daily` / `DailySingle`, it is calculated from the daily `TimerConf`.

For `Duration`, it displays the configured OFF duration.

For `Countdown`, it displays the time left until OFF (`--` if nothing is pending).

---

## WeeklyStatus

Displays information about matching weekly schedule entries and the resulting relay state.

Example:

```text
2 entries today, relay ON
```

---

## ScheduleBuilderURL

Provides the URL of the Weekly Schedule Builder.

It is disabled by default in the entity list.

---

## WiFiSSID / WiFiIP / WiFiSignal

Diagnostic sensors for the current WiFi connection.

```text
WiFiSSID     -> connected network name
WiFiIP       -> current IP address
WiFiSignal   -> RSSI in dBm
```

All three are disabled by default in the entity list and can be enabled individually in Home Assistant if needed.

`WiFiSignal` reports RSSI, not SNR — ESP8266/ESP32 don't expose the noise floor needed for a true SNR value.

---

# Web Interface

The integrated ESPHome web server provides:

- Relay control
- ChildLock
- TimerMode
- TimerConf
- PowerONMode
- Runtime information
- Restart
- Logger settings

Access the web interface at:

```text
http://DEVICE_IP
```

The web interface is protected by the configured `webgui_password`.

---

# Flash Wear Protection

BrAiNPlug uses ESPHome preference storage.

Recommended configuration:

```yaml
preferences:
  flash_write_interval: 30s
```

Normal preference writes remain delayed to reduce flash wear.

Important relay-state/runtime information is synchronized immediately after relay changes where required.

---

# Troubleshooting

## Device does not boot

Check the GPIO assignments.

On ESP8266 devices, special attention must be paid to boot-strapping pins such as:

```text
GPIO0
```

Incorrect wiring or an incorrect GPIO assignment can prevent normal startup.

For ESP32 devices, verify the board definition and GPIO assignments for the specific hardware.

---

## Timer does not switch

Check:

- WiFi connection (not needed for `Countdown`)
- SNTP time synchronization (not needed for `Countdown`)
- `TimerMode`
- `TimerConf`
- Correct `TimerConf` syntax for the selected mode

Examples:

```text
Daily:
06:00:00-22:00:00
```

```text
Weekly:
0600-0800:MoTuWeThFr
```

```text
Duration:
00:00:10/00:00:05
```

---

## ActualDuration shows `NA`

The device needs a valid time source.

Wait until:

```text
SystemClock
```

shows a valid time.

---

## Power values are incorrect

Check the hardware-specific:

```yaml
voltage_divider:
current_resistor:
power_multiply:
```

Calibration values from another plug should not automatically be copied to a different hardware design.

---

# Project Information

## Current Release

**v1.6.9**  

Known issues:
None

Released: **2026-12-28**

Highlights:

- New `LEDMode` setting (web UI / ESPHome API)
- New `Toggle` PowerONMode
- New `Countdown` timer mode
- MQTT control and state integration
- ESP32 Web Bluetooth control
- Authenticated BLE GATT interface
- Encrypted BLE link, pairing confirmed with the plug button
- BrAiNPlug-Control supports both MQTT and BLE
- Zigbee on the ALLNET ALL3079-S (ESP32-C6)
- Clock from the Zigbee network, WiFi only as fallback
- Zigbee start-up behavior linked to `PowerONMode`

Platform:

```text
ESPHome
ESP8266 / ESP8285 / ESP32
```

Main firmware packages:

```text
base-brainplug.yaml
base-brainplug-esp32.yaml
pwrmeter-brainplug.yaml
pwrmeter-brainplug-esp8266.yaml
pwrmeter-bl0942-brainplug.yaml
zigbee-brainplug.yaml
```

# Credits

Built with:

- ESPHome
- Home Assistant
- ESP8266 / ESP32 platforms

Special thanks:

- **Claude & ChatGPT** - CODE / README / CONFIG
- RIP Plugs: 1x EU3S (Bootloop)

---

# License

```text
BrAiNPub_OSO_FFA

(c)2026 by BrAiNee
```
