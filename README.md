# Smart Desk & Productivity Tracker

An end-to-end IoT presence tracking system that monitors time spent at a desk using an **ESP32** and an **HC-SR04 ultrasonic sensor**, logs events via a **FastAPI** backend into **SQLite**, and visualizes activity on a live **HTML dashboard**.

## Features
- **Ultrasonic Presence Detection:** Uses an HC-SR04 sensor with a configurable sitting baseline (`60 cm ± 15 cm`) and a 30-second away debounce timeout.
- **Hardware Safety:** 3 × 1 kΩ voltage divider steps the HC-SR04 `ECHO` pin down from 5V to ~3.33V to protect the ESP32 GPIO.
- **REST API & Persistent Storage:** FastAPI backend stores timestamped `present`/`away` events in SQLite (`desk_tracker.db`).
- **Web Dashboard:** Auto-refreshing dark-mode dashboard served at `/dashboard`.

## Hardware Wiring
| HC-SR04 Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| VCC | VIN / 5V | Direct |
| GND | GND | Shared ground |
| TRIG | GPIO 5 | Direct |
| ECHO | GPIO 18 | Through 1 kΩ / 2 kΩ (3 × 1 kΩ) voltage divider |

## Screenshots
### Live Dashboard
![Dashboard](docs/dashboard.png)

### Hardware Setup
![Circuit](docs/circuit.jpg)

### Serial Monitor Output
![Serial Monitor](docs/serial-monitor.png)

## How to Run Locally

### 1. Backend (FastAPI + SQLite)
```bash
cd backend
python -m venv venv
.\venv\Scripts\activate
pip install -r requirements.txt
uvicorn main:app --host 0.0.0.0 --port 8000 --reload
```
- Dashboard: `http://127.0.0.1:8000/dashboard`
- API Docs: `http://127.0.0.1:8000/docs`

### 2. Firmware (ESP32)
1. Copy `esp32/secrets.example.h` to `esp32/secrets.h`.
2. Fill in your Wi-Fi credentials and your PC's local IPv4 address.
3. Open `esp32/smart_desk_tracker.ino` in Arduino IDE, select your ESP32 board, and upload.