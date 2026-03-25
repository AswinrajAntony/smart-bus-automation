# Smart Bus Automation — RFID Fare Collection & Seat Monitoring

[![IEEE ICEES 2025](https://img.shields.io/badge/IEEE-ICEES%202025-blue?style=flat-square)](https://ieeexplore.ieee.org)
[![Live Demo](https://img.shields.io/badge/Live%20Demo-esskay--012024.live-brightgreen?style=flat-square)](http://esskay-012024.live/bus/index.php)
[![Platform](https://img.shields.io/badge/ESP32-Embedded%20C-red?style=flat-square)](https://www.espressif.com/)

This is my final year B.E. project, published at **IEEE ICEES 2025**. The idea came from a straightforward problem — bus passengers still queue up, handle cash, and have no idea if there's a seat available before boarding. This system handles all three using an RFID card, an ESP32, and a PHP backend.

**Live web app:** http://esskay-012024.live/bus/index.php

---

## What it does

Each passenger gets an RFID card linked to a digital account. When they board, they tap the card on an RC522 reader at the entrance — the system logs the entry stop and increments the passenger count. On exit, they tap again. The system calculates the fare based on distance between entry and exit stops, deducts it from their account, and decrements the count.

The available seat count (total capacity minus current passengers) is shown on a 16x2 LCD. Passengers waiting at the next stop can see this before boarding.

Everything syncs to a PHP/MySQL backend over Wi-Fi via HTTP GET. There's a web dashboard where passengers can check their balance, travel history, and past transactions. Admins can manage accounts and recharge cards from a separate login.

---

## Hardware

| Component | Details |
|---|---|
| Microcontroller | ESP32 (Wi-Fi + dual core) |
| RFID Reader | RC522 — 13.56 MHz over SPI |
| Passenger Detection | Two IR sensor modules (entry + exit) |
| Display | 16x2 LCD over I2C (address 0x27) |
| Buzzer | Active buzzer on GPIO 16 |

**Pin mapping:**

| GPIO | Connected to |
|---|---|
| 5 | RC522 SS |
| 4 | RC522 RST |
| 18 | SPI SCK |
| 19 | SPI MISO |
| 23 | SPI MOSI |
| 21 | LCD SDA |
| 22 | LCD SCL |
| 16 | Buzzer |

---

## How the firmware works

The main loop runs continuously, checking for a new card on each iteration. When a card is detected, it reads the UID and decides check-in or check-out based on the current travel state flag. Valid taps fire an HTTP GET to the backend with the user ID and action type (`checkin` / `checkout`). Invalid cards get a long buzzer beep and an error message on the LCD.

A 3-second debounce prevents double-reads on the same tap.

```
Card tap (entry)  →  logs check-in, count+1, LCD: "Travel Started"
Card tap (exit)   →  logs check-out, calculates fare, deducts balance, count-1
Server response   →  printed on LCD for 3 seconds, then resets
```

Serial output at 115200 baud logs the full request/response cycle, which makes debugging straightforward.

---

## Setup

You'll need Arduino IDE with the ESP32 board package installed.

Libraries — install via Library Manager:
- `MFRC522`
- `LiquidCrystal_I2C`

Clone the repo and open `main.ino`. Update the credentials at the top of the file:

```cpp
const char* ssid     = "your_wifi";
const char* password = "your_password";
String serverName    = "http://your-server.com/bus/api.php";
String validUID      = "YOUR_CARD_UID";  // do one scan via Serial Monitor to find this
String userID        = "1001";
```

Flash to the ESP32, open Serial Monitor at 115200 baud, and tap your card.

---

## Results

Tested with multiple RFID cards and back-to-back tap sequences. Card read latency was consistently under a second. The IR sensor count stayed accurate across 50+ entry/exit cycles. The web app handled concurrent logins from passenger and admin accounts without issues.

One limitation we ran into: if two passengers tap within the 3-second debounce window, only the first tap registers. A queue-based approach would be needed for real high-throughput deployment.

---

## Publication

> Aswin Raj A, Kishok S, Hema Balaji M, Kiruthik M, Vaishnavi K  
> *"Smart Bus Automation Using RFID for Automatic Fare Collection and Seat Availability Display"*  
> IEEE 11th International Conference on Electrical Energy Systems (ICEES 2025)  
> KGiSL Institute of Technology, Coimbatore

---

## What's next

A few things worth adding if this gets extended:

- GPS to calculate fare based on actual route distance rather than stop index
- UPI integration for balance recharge directly from the web app
- Replace polling with WebSockets for live seat count updates
- Multi-bus support with a centralized admin panel

---

## Team

Aswin Raj A (firmware + IoT integration), Hema Balaji M (hardware), Kiruthik M (web app), Kishok S (testing)  
Supervised by Mrs. K. Vaishnavi — KGiSL Institute of Technology
