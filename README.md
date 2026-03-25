# 🚌 Smart Bus Automation System
### RFID-Based Automatic Fare Collection & Real-Time Seat Availability Display

[![IEEE Paper](https://img.shields.io/badge/IEEE-ICEES%202025-blue?style=flat-square&logo=ieee)](https://ieeexplore.ieee.org)
[![Platform](https://img.shields.io/badge/Platform-ESP32-red?style=flat-square&logo=espressif)](https://www.espressif.com/)
[![Language](https://img.shields.io/badge/Language-Embedded%20C-green?style=flat-square&logo=c)](https://en.wikipedia.org/wiki/Embedded_C)
[![Protocol](https://img.shields.io/badge/Protocols-SPI%20%7C%20I2C%20%7C%20UART-orange?style=flat-square)]()
[![Live Demo](https://img.shields.io/badge/Live%20Demo-esskay--012024.live-brightgreen?style=flat-square&logo=google-chrome)](http://esskay-012024.live/bus/index.php)

---

## 📌 Overview

A fully automated smart public transportation system that replaces manual ticketing using **RFID technology** and **IoT integration**. Passengers tap in/out using RFID cards — the system automatically calculates distance-based fares, deducts from digital accounts, monitors real-time seat availability, and displays data on an LCD and external LED screen.

> 📄 **Published at IEEE ICEES 2025** — *"Smart Bus Automation Using RFID for Automatic Fare Collection and Seat Availability Display"*

**🌐 Live Web App:** [esskay-012024.live/bus/index.php](http://esskay-012024.live/bus/index.php)

---

## ✨ Key Features

| Feature | Description |
|---|---|
| 🪪 RFID Tap-In / Tap-Out | Contactless check-in and check-out via RC522 module |
| 💸 Automatic Fare Deduction | Distance-based fare calculated and deducted from digital account |
| 👥 Real-Time Passenger Count | IR sensors track entries and exits continuously |
| 💺 Seat Availability Display | Available seats shown on external LED/LCD display |
| 🌐 Web Application | Passengers view travel history, balance, and transaction details |
| 🔔 Low Balance Alert | Automated notification when account balance is low |
| 🔒 Admin Dashboard | Admins manage user accounts and recharge cards |

---

## 🛠️ Hardware Components

```
┌─────────────────────────────────────────────┐
│           SYSTEM ARCHITECTURE               │
│                                             │
│  [RFID RC522] ──SPI──┐                      │
│  [IR Sensor Entry] ──┤                      │
│  [IR Sensor Exit]  ──┼──► ESP32 ──► [LCD]   │
│  [Active Buzzer]   ──┘      │               │
│                             └──► [Server]   │
│                                    │        │
│                               [Web App]     │
└─────────────────────────────────────────────┘
```

| Component | Specification |
|---|---|
| Microcontroller | ESP32 (Dual-core, Wi-Fi + BT) |
| RFID Module | RC522 (13.56 MHz, SPI) |
| Passenger Sensors | IR Sensor Modules (Entry + Exit) |
| Display | 16x2 LCD with I2C backpack (0x27) |
| Alert | Active Buzzer (GPIO 16) |
| Communication | Wi-Fi (HTTP GET to PHP backend) |

---

## ⚙️ Pin Configuration

| ESP32 GPIO | Component | Function |
|---|---|---|
| GPIO 5 | RC522 SS | RFID SPI Chip Select |
| GPIO 4 | RC522 RST | RFID Reset |
| GPIO 18 | RC522 SCK | SPI Clock |
| GPIO 19 | RC522 MISO | SPI Data In |
| GPIO 23 | RC522 MOSI | SPI Data Out |
| GPIO 21 | LCD SDA | I2C Data |
| GPIO 22 | LCD SCL | I2C Clock |
| GPIO 16 | Buzzer | Alert Output |

---

## 💻 Software Stack

**Firmware (ESP32)**
- Language: Embedded C / Arduino framework
- Libraries: `MFRC522`, `LiquidCrystal_I2C`, `WiFi`, `HTTPClient`
- IDE: Arduino IDE

**Backend & Web App**
- Server: PHP + MySQL
- Features: User registration, login, fare tracking, admin panel
- Live at: `http://esskay-012024.live/bus/index.php`

---

## 🔄 System Flow

```
Passenger Boards Bus
        │
        ▼
  TAP RFID Card (Entry)
        │
        ▼
  System records Entry Point
  Passenger count +1
  LCD: "Travel Started"
  Buzzer: 1 short beep
        │
    [Journey]
        │
        ▼
  TAP RFID Card (Exit)
        │
        ▼
  System records Exit Point
  Calculates distance & fare
  Deducts from digital account
  Passenger count -1
  LCD: "Travel Finished - Deducting..."
  Buzzer: 2 beeps
        │
        ▼
  Data synced to Web Server
  Travel history updated
```

---

## 🚀 Getting Started

### Prerequisites
- Arduino IDE with ESP32 board support
- Required libraries (install via Library Manager):
  ```
  MFRC522
  LiquidCrystal_I2C
  ```

### Setup

1. **Clone the repository**
   ```bash
   git clone https://github.com/AswinrajAntony/smart-bus-automation.git
   cd smart-bus-automation
   ```

2. **Configure WiFi and Server** in `main.ino`
   ```cpp
   const char* ssid     = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   String serverName    = "http://your-server.com/bus/api.php";
   ```

3. **Set your RFID card UID**
   ```cpp
   String validUID = "YOUR_CARD_UID"; // Read using Serial Monitor first
   String userID   = "1001";
   ```

4. **Upload to ESP32** via Arduino IDE

5. **Open Serial Monitor** at `115200 baud` to view logs

---

## 📊 Results

- ✅ RFID card detection: **< 1 second response time**
- ✅ Passenger count accuracy: **Real-time, direction-aware via dual IR sensors**
- ✅ Web app: **Live with user + admin modules**
- ✅ Fare deduction: **Automatic HTTP sync to server on each tap**
- ✅ System stability: **Continuous loop with 3-second scan debounce**

---

## 📄 Publication

> **Aswin Raj A**, Kishok S, Hema Balaji M, Kiruthik M, Vaishnavi K  
> *"Smart Bus Automation Using RFID for Automatic Fare Collection and Seat Availability Display"*  
> **IEEE 11th International Conference on Electrical Energy Systems (ICEES 2025)**  
> KGiSL Institute of Technology, Coimbatore, India

---

## 👥 Team

| Name | Role |
|---|---|
| Aswin Raj A | Team Lead, Firmware & IoT Integration |
| Hema Balaji M | Hardware & Sensor Integration |
| Kiruthik M | Web Application Development |
| Kishok S | Testing & Documentation |
| Mrs. K. Vaishnavi | Project Supervisor |

---

## 🔮 Future Enhancements

- [ ] GPS integration for real-time bus tracking
- [ ] Mobile app (Android/iOS) for balance recharge
- [ ] UPI / Razorpay payment gateway integration
- [ ] Cloud storage (AWS / Firebase) for scalability
- [ ] OTP-based authentication
- [ ] Multi-bus city-scale deployment

---

## 📜 License

This project is for academic and demonstration purposes.  
© 2025 Aswin Raj A — KGiSL Institute of Technology

---

<p align="center">
  Built with ❤️ using ESP32 + RFID + IoT &nbsp;|&nbsp; IEEE Published 2025
</p>
