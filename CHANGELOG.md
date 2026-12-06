# Changelog

All notable changes to ESP32 Kebun Pintar are documented here.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
and this project uses [Semantic Versioning](https://semver.org/).

## 1.0.0 - 2026-12-06

First public release.

### Added

- Smart-garden firmware: reads a capacitive soil-moisture sensor, posts readings to
  IOT Hub, and drives a water pump through a relay.
- Automatic watering with a dry-soil threshold, cooldown between cycles, and a maximum
  pump-on time.
- Local HTTP control: `GET /pump?sec=N` (and `sec=0` to stop).
- CI build check with arduino-cli (ESP32 core only - WebServer, HTTPClient and Wi-Fi
  come from the core).
- English and Indonesian documentation.
