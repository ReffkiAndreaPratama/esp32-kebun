# ESP32 Kebun Pintar

Soil-moisture sensor + water pump connected to [IOT Hub](https://github.com/ReffkiAndreaPratama/iot-hub):
sensor data lands on the dashboard, the pump can be controlled from the dashboard/phone,
and there is automatic watering with safeguards.

![Platform: ESP32](https://img.shields.io/badge/platform-ESP32-E7352C)
![Arduino: ESP32 core](https://img.shields.io/badge/libraries-ESP32%20core%20only-00979D)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

## Hardware

| Part | Example |
| --- | --- |
| MCU | ESP32 dev module |
| Soil sensor | Capacitive (analog) - lasts longer than resistive |
| Relay | 1-channel relay module for the pump |
| Pump | Mini DC pump (use a separate adapter, never the ESP32 3V3) |

Wiring:

| Component | ESP32 |
| --- | --- |
| Sensor AOUT | GPIO 34 (ADC1 - required, ADC2 does not work while Wi-Fi is active) |
| Sensor VCC / GND | 3V3 / GND |
| Relay IN | GPIO 26 |
| Relay VCC / GND | 5V / GND |

## Setup

1. Adjust `WIFI_SSID`, `WIFI_PASS`, `HUB_HOST` in `esp32_kebun.ino`.
2. Calibrate `DRY_ADC` / `WET_ADC`: open the Serial Monitor and read the value with the
   sensor in the air and in water.
3. Run IOT Hub on the PC, then flash the ESP32.
4. Manual control: `http://ESP32-IP/pump?sec=5` waters for 5 seconds.

## IOT Hub integration

The sensor appears as `tanah-tanaman` (field `moisture`). Example automation rule in
`iot-hub/config/hub.json` so the hub can also trigger the pump:

```json
{ "id": "siram-kering", "name": "Siram saat kering", "enabled": true,
  "sensor": "tanah-tanaman", "field": "moisture", "op": "<", "value": 20,
  "device": "pompa", "state": "on", "cooldownSec": 600 }
```

with the device:

```json
"pompa": { "name": "Pompa Kebun", "on": "http://ESP32-IP/pump?sec=10", "off": "http://ESP32-IP/pump?sec=0" }
```

## Safeguards

- Automatic watering runs at most `AUTO_WATER_SECONDS` (5 s) per cycle.
- At least 10 minutes between automatic waterings.
- Manual control from the hub still works at any time.

## Limitations

- The firmware has not been compiled/tested on a device by me (no physical ESP32).
- The capacitive sensor needs per-unit calibration; the default values are estimates.

## License

[MIT](LICENSE) © Reffki Andrea Pratama

Bahasa Indonesia: [README.id.md](README.id.md)
