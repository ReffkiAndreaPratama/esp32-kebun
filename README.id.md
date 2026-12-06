# ESP32 Kebun Pintar

Sensor kelembapan tanah + pompa air, terhubung ke [IOT Hub](https://github.com/ReffkiAndreaPratama/iot-hub):
data sensor masuk dashboard, pompa bisa dikontrol dari dashboard/HP, dan ada penyiraman otomatis dengan pengaman.

![Platform: ESP32](https://img.shields.io/badge/platform-ESP32-E7352C)
![Arduino: ESP32 core](https://img.shields.io/badge/libraries-ESP32%20core%20only-00979D)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

## Hardware

| Bagian | Contoh |
| --- | --- |
| MCU | ESP32 dev module |
| Sensor tanah | Kapasitif (analog) - lebih awet dari resistif |
| Relay | Modul relay 1 channel untuk pompa |
| Pompa | Pompa mini DC (pakai adaptor terpisah, jangan dari 3V3 ESP32) |

Wiring:

| Komponen | ESP32 |
| --- | --- |
| Sensor AOUT | GPIO 34 (ADC1 - wajib, ADC2 tidak jalan bersama Wi-Fi) |
| Sensor VCC / GND | 3V3 / GND |
| Relay IN | GPIO 26 |
| Relay VCC / GND | 5V / GND |

## Setup

1. Sesuaikan `WIFI_SSID`, `WIFI_PASS`, `HUB_HOST` di `esp32_kebun.ino`.
2. Kalibrasi `DRY_ADC` / `WET_ADC`: buka Serial Monitor, baca nilai saat sensor di udara dan di air.
3. Jalankan IOT Hub di PC, lalu flash ESP32.
4. Kontrol manual: `http://IP-ESP32/pump?sec=5` menyiram 5 detik.

## Integrasi IOT Hub

Sensor muncul sebagai `tanah-tanaman` (field `moisture`). Contoh aturan otomasi di
`iot-hub/config/hub.json` agar hub juga bisa memicu pompa:

```json
{ "id": "siram-kering", "name": "Siram saat kering", "enabled": true,
  "sensor": "tanah-tanaman", "field": "moisture", "op": "<", "value": 20,
  "device": "pompa", "state": "on", "cooldownSec": 600 }
```

dengan perangkat:

```json
"pompa": { "name": "Pompa Kebun", "on": "http://IP-ESP32/pump?sec=10", "off": "http://IP-ESP32/pump?sec=0" }
```

## Pengaman

- Pompa otomatis maksimal `AUTO_WATER_SECONDS` (5 dtk) per siraman.
- Jeda minimal 10 menit antar siraman otomatis.
- Manual dari hub tetap bisa kapan saja.

## Batasan

- Firmware belum dikompilasi/diuji di perangkat oleh saya (tidak ada ESP32 fisik).
- Sensor kapasitif perlu kalibrasi per unit; nilai default hanya perkiraan.

## Lisensi

[MIT](LICENSE) © Reffki Andrea Pratama

English: [README.md](README.md)
