# 🚗 Smart Parking System for Pune Urban Area (IoT Project)

An **IoT-based Smart Parking System** using **ESP32**, **Ultrasonic Sensors**, and **Firebase Realtime Database** to detect free parking slots and guide drivers using GPS coordinates.

---

## 🧭 Features
- Detects vehicle presence using **HC-SR04 ultrasonic sensors**
- Displays **Free/Full** status on LCD (I²C)
- Uploads real-time status to **Firebase Realtime Database**
- Uses **GPS (NEO-6M)** to share live location
- Suggests the nearest parking spot (Parking1 or Parking2)
- Ready for **web dashboard** or **mobile navigation**

---

## ⚙️ Hardware Setup

| Component | Description |
|------------|--------------|
| ESP32 | Main IoT Controller |
| HC-SR04 ×3 | Ultrasonic Sensors for slots |
| LCD (16×2 I²C) | Display status |
| GPS NEO-6M | Live coordinates |
| Wi-Fi | Cloud connection |
| Firebase | Data storage & dashboard backend |

---

## 🧩 Pin Connections

| Component | Pin | ESP32 GPIO |
|------------|-----|------------|
| HC-SR04 (P1) | TRIG | 4 |
| HC-SR04 (P1) | ECHO | 5 |
| HC-SR04 (P2) | TRIG | 18 |
| HC-SR04 (P2) | ECHO | 27 |
| HC-SR04 (P3) | TRIG | 21 |
| HC-SR04 (P3) | ECHO | 22 |
| LCD (I²C) | SDA | 23 |
| LCD (I²C) | SCL | 19 |
| GPS NEO-6M | TX | 25 |
| GPS NEO-6M | RX | 16 |
| Power | VCC | 3.3V |
| Ground | GND | GND |

---

## 🌐 Firebase Realtime Database Structure

```json
{
  "SmartParking": {
    "Parking1": {
      "P1": "Free",
      "P2": "Full",
      "Lat": 18.5204,
      "Lon": 73.8567
    },
    "Parking2": {
      "P3": "Free",
      "Lat": 18.5289,
      "Lon": 73.8720
    },
    "Recommended": "Parking1"
  }
}
