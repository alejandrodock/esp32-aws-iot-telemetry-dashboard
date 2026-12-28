# ESP32 AWS IoT Core Telemetry & Real-Time React Dashboard

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Firmware: ESP32 / Arduino](https://img.shields.io/badge/MCU-ESP32%20MQTT%20TLS-E7352C.svg)]()
[![Cloud: AWS IoT Core + WebSockets](https://img.shields.io/badge/Cloud-AWS%20IoT%20Core-FF9900.svg)]()
[![Frontend: React 19](https://img.shields.io/badge/Frontend-React-61DAFB.svg)]()

An end-to-end IoT environmental monitoring prototype built for the **FEXIING Engineering Fair**: an **ESP32** node acquires environmental telemetry (`DHT11`, `BMP280`, soil moisture, UV index), synchronizes time via **NTP**, and publishes JSON payloads over **mutual-TLS MQTT (port 8883)** to **AWS IoT Core**, while a **React** dashboard streams real-time updates over **AWS API Gateway WebSockets**.

---

## Live Dashboard Screenshot & Sample MQTT Payload

![ESP32 Real-Time Telemetry Dashboard](docs/screenshots/telemetry-dashboard.png)

### Sample Telemetry Frame Published by ESP32 (`esp32/multisensor/data`)

```json
{
  "device_id": "esp32-multisensor-node",
  "timestamp": 120450,
  "dht11_temperature": 23.4,
  "dht11_humidity": 52.0,
  "bmp280_temperature": 23.85,
  "bmp280_pressure": 1013.2,
  "soil_moisture": 64.0,
  "uv_intensity_volt": 1.42
}
```

---

## System Architecture

```mermaid
flowchart LR
  ESP["ESP32 Node\n(DHT11 · BMP280 · Soil · UV)"] -->|MQTT over mTLS :8883\nX.509 Device Certs| IOT["AWS IoT Core"]
  IOT -->|IoT Rule / Lambda| APIGW["AWS API Gateway\nWebSocket API"]
  APIGW -->|Live JSON Stream| UI["React Live Dashboard\n(Auto-Reconnecting WS)"]
```

---

## Setup & Usage

### 1. ESP32 Firmware (`firmware/`)
1. Copy `firmware/secret.example.h` to `firmware/secret.h` *(ignored by Git)* and populate your local Wi-Fi SSID/password, AWS IoT Core endpoint, Thing Name, Amazon Root CA 1, device certificate, and private key.
2. Install Arduino libraries: `PubSubClient`, `ArduinoJson`, `DHT sensor library`, and `Adafruit BMP280`.
3. Flash `firmware/esp32_aws_iot_telemetry.ino` to your ESP32 board.

### 2. Real-Time React Dashboard (`dashboard/`)
```bash
cd dashboard
cp .env.example .env.local
# Set REACT_APP_WS_URL in .env.local
npm install
npm start
```

> **Security:** All X.509 keys/certs (`*.pem`, `*.key`, `*.crt`), `firmware/secret.h`, and `.env.local` are excluded via `.gitignore`.

---

## Author & License

Developed by **Ivan Alejandro Mendoza Mendoza** (`iamendoza@ieee.org`). Licensed under the [MIT License](LICENSE).
