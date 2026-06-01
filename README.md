# LoRa Peer-to-Peer Wireless Communication

> Peer-to-peer wireless messaging system using two Heltec WiFi LoRa 32 V3 boards (ESP32-S3 + SX1262 transceiver) operating on the 915 MHz band with OLED display feedback.

![Language](https://img.shields.io/badge/Language-C++-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Board](https://img.shields.io/badge/Board-Heltec_LoRa_32_V3-00D4FF?style=flat-square)
![MCU](https://img.shields.io/badge/MCU-ESP32--S3-E7352C?style=flat-square&logo=espressif&logoColor=white)
![Radio](https://img.shields.io/badge/Radio-SX1262_915MHz-FF6900?style=flat-square)
![IDE](https://img.shields.io/badge/IDE-Arduino_IDE-00979D?style=flat-square&logo=arduino&logoColor=white)
![Status](https://img.shields.io/badge/Status-Complete-00FF94?style=flat-square)

---

## Overview

This project implements a **peer-to-peer wireless communication system** using two **Heltec WiFi LoRa 32 V3** development boards. One board acts as the transmitter, broadcasting incrementing messages every 3 seconds over the 915 MHz LoRa band. The second board acts as the receiver, displaying incoming messages alongside RSSI and SNR signal quality metrics on its built-in OLED screen.

---

## Hardware

| Component | Detail |
|-----------|--------|
| Board | Heltec WiFi LoRa 32 V3 (×2) |
| MCU | ESP32-S3 |
| Radio Transceiver | Semtech SX1262 |
| Frequency | 915 MHz (North America) |
| Display | 0.96" OLED (SSD1306, 128×64) |
| Interface | SPI (radio) · I2C (OLED) |

---

## Pin Mapping — SX1262 on Heltec V3

| Signal | Pin |
|--------|-----|
| NSS (CS) | GPIO 5 |
| DIO1 | GPIO 14 |
| NRST | GPIO 12 |
| BUSY | GPIO 13 |
| Vext (OLED power) | Vext pin |

---

## Files

| File | Description |
|------|-------------|
| `lora_transmitter.ino` | Transmitter — broadcasts messages every 3 seconds |
| `lora_receiver.ino` | Receiver — listens and displays messages + signal quality |

---

## How It Works

```
Transmitter                          Receiver
─────────────────                    ────────────────────
Initialize SX1262 @ 915 MHz    →     Initialize SX1262 @ 915 MHz
Build message "Hello N"        →     Enter receive mode
Transmit over LoRa             →     Decode incoming packet
Show status on OLED            →     Display message + RSSI + SNR
Wait 3 seconds                 →     Loop back to listen
Loop                           →
```

---

## Setup

### Requirements
- Arduino IDE with ESP32 board package installed
- Libraries:
  - `RadioLib` — LoRa radio control
  - `HT_SSD1306Wire` — Heltec OLED display

### Install Libraries
```
Arduino IDE → Tools → Manage Libraries
→ Search "RadioLib" → Install
→ Search "Heltec ESP32" → Install (includes HT_SSD1306Wire)
```

### Flash
1. Connect Heltec board via USB
2. Select board: **Heltec WiFi LoRa 32 V3**
3. Upload `lora_transmitter.ino` to one board
4. Upload `lora_receiver.ino` to the second board
5. Power both — transmitter sends, receiver displays

---

## Serial Output

**Transmitter:**
```
[Radio] Initialization successful
[TX] Sending: Hello 0
[TX] Transmission successful
[TX] Sending: Hello 1
[TX] Transmission successful
```

**Receiver:**
```
[Radio] Initialization successful
[RX] Waiting for message...
[RX] Message received: Hello 0
[RX] RSSI: -45 dBm
[RX] SNR:  9.5 dB
```

---

## Challenges & Learnings

- **Vext power rail** must be enabled before OLED initialization on Heltec V3 — missing this causes display failure
- **SX1262 pin mapping** differs from SX1276-based boards — pin assignments must match the V3 schematic exactly
- **RadioLib** provides a cleaner abstraction over raw SX1262 registers compared to older LoRa libraries
- **915 MHz** is the correct ISM band for North America — 868 MHz is for Europe

---

## Author

**Romil Chauhan** — Computer Engineering Technology, Seneca Polytechnic
📧 chauhanromil1@gmail.com
🌐 [romilchauhan.github.io](https://romilchauhan.github.io)
💼 [linkedin.com/in/romilchauhan1111](https://linkedin.com/in/romilchauhan1111)
