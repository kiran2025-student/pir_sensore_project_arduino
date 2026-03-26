# 🔴 PIR Security System

A motion-triggered security alarm built on Arduino. Detects intruders using a PIR sensor, displays real-time status on a 16×2 I2C LCD, activates a buzzer, and switches between green (secure) and red (alert) LEDs — all under $26 in parts.

![Arduino](https://img.shields.io/badge/Platform-Arduino%20Uno%2FNano-00979D?style=flat&logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/Language-C%2B%2B%2FArduino-blue?style=flat)
![License](https://img.shields.io/badge/License-MIT-green?style=flat)
![Status](https://img.shields.io/badge/Status-Working-brightgreen?style=flat)

---

## 📷 Demo

> _Add a photo or short GIF of your completed build here._  
> Tip: Place it in an `images/` folder and reference it as `![Demo](images/demo.jpg)`

---

## 🗂️ Repository Structure

```
pir-security-system/
├── src/
│   └── pir_security_system.ino   ← Main Arduino sketch
├── schematics/
│   └── wiring_diagram.txt        ← Full ASCII wiring reference
├── docs/
│   ├── bill_of_materials.csv     ← Component list with costs
│   └── TROUBLESHOOTING.md        ← Common issues and fixes
├── images/                       ← (Add your build photos here)
├── .gitignore
├── LICENSE
└── README.md
```

---

## ⚡ Features

- **30-second warm-up** — LCD shows "System Booting" while PIR stabilises
- **Live LCD status** — `SYSTEM SECURE` ↔ `!! INTRUDER !!` in real time
- **Dual LED indicators** — Green = secure, Red = alert
- **Pulsing buzzer alarm** — 1 kHz passive buzzer beeps on motion
- **Serial monitor logging** — State-change events logged at 9600 baud
- **State-change detection** — Serial output fires only on transitions, not every loop tick
- **`#define` constants** — All timing and pin values easy to tune at the top of the sketch

---

## 🛒 Bill of Materials

| Component | Spec | Qty | Est. Cost |
|---|---|---|---|
| Arduino Uno / Nano | ATmega328P | 1 | $5–$10 |
| PIR Motion Sensor | HC-SR501 | 1 | $1–$3 |
| 16×2 LCD | HD44780 + I2C backpack | 1 | $2–$5 |
| Green LED | 5 mm | 1 | $0.10 |
| Red LED | 5 mm | 1 | $0.10 |
| Passive Buzzer | 3–5V piezo | 1 | $0.50 |
| Resistor | 220Ω | 2 | $0.05 |
| Breadboard | Half/full size | 1 | $1–$3 |
| Jumper Wires | M-M | ~15 | $1–$2 |
| USB Cable | Type-B or Mini-B | 1 | $1–$2 |

**Total: ~$11–$26**  
Full CSV with descriptions: [`docs/bill_of_materials.csv`](docs/bill_of_materials.csv)

---

## 🔌 Wiring

### Quick Reference Table

| Component | Component Pin | Arduino Pin |
|---|---|---|
| PIR HC-SR501 | VCC | 5V |
| PIR HC-SR501 | GND | GND |
| PIR HC-SR501 | OUT | D2 |
| Green LED (+) | Anode | D3 → 220Ω |
| Green LED (–) | Cathode | GND |
| Red LED (+) | Anode | D4 → 220Ω |
| Red LED (–) | Cathode | GND |
| Passive Buzzer (+) | + | D8 |
| Passive Buzzer (–) | – | GND |
| I2C LCD | VCC | 5V |
| I2C LCD | GND | GND |
| I2C LCD | SDA | A4 |
| I2C LCD | SCL | A5 |

### ASCII Schematic

```
                    ┌──────────────────────────────┐
                    │        Arduino Uno            │
                    │                               │
              5V ───┤ 5V    D2 ─────────── PIR OUT  │
             GND ───┤ GND   D3 ─[220Ω]─── Green(+) │
                    │       D4 ─[220Ω]─── Red(+)    │
                    │       D8 ─────────── Buzzer(+) │
                    │       A4 ─────────── LCD SDA   │
                    │       A5 ─────────── LCD SCL   │
                    └──────────────────────────────┘

  All (–) legs → GND        PIR VCC/LCD VCC → 5V
```

Full annotated diagram: [`schematics/wiring_diagram.txt`](schematics/wiring_diagram.txt)

---

## 💻 Software Setup

### 1. Install Arduino IDE
Download from [arduino.cc/en/software](https://www.arduino.cc/en/software)

### 2. Install Required Library
1. Open Arduino IDE
2. **Sketch → Include Library → Manage Libraries**
3. Search: `LiquidCrystal_I2C` by *Frank de Brabander*
4. Click **Install**

### 3. Upload the Sketch
```
1. Open  src/pir_security_system.ino
2. Tools → Board   →  Arduino Uno (or Nano)
3. Tools → Port    →  COMx (Windows) / /dev/ttyUSBx (Linux/Mac)
4. Click Upload ▶
```

> **Quick test mode:** Change `WARMUP_MS` from `30000` to `5000` in the `#define` block at the top of the sketch. Change it back for real deployment.

---

## 🔧 How the PIR Sensor Works

The HC-SR501 uses two pyroelectric elements to detect a change in infrared energy across its field of view. When a warm object (person) moves across the lens, the differential signal triggers the `OUT` pin HIGH.

### Tuning the Potentiometers

On the back of the HC-SR501 are two orange potentiometers:

```
  ┌──────────────────────────┐
  │  Back of HC-SR501        │
  │  ●  Sx     Tx  ●         │
  └──────────────────────────┘
```

| Pot | Controls | CW = More | CCW = Less |
|---|---|---|---|
| **Sx** (Sensitivity) | Detection range ~3 m–7 m | Longer range | Shorter range |
| **Tx** (Time Delay) | How long OUT stays HIGH | Longer hold | Shorter hold |

Start both at centre. Fine-tune after the system is running.

---

## 🔁 Logic Flow

```
Power On
    │
    ▼
┌─────────────────────────────┐
│  Warm-Up (30 s)             │
│  LCD: "System Booting.."    │
│  All outputs OFF            │
└──────────────┬──────────────┘
               ▼
       ┌───────────────┐
       │   Read PIR    │ ◄──────────────────┐
       └──────┬────────┘                    │
              │                             │
        HIGH (motion)                 LOW (clear)
              │                             │
              ▼                             ▼
    ┌──────────────────┐        ┌──────────────────────┐
    │  RED LED ON      │        │  GREEN LED ON         │
    │  LCD: INTRUDER   │        │  LCD: SYSTEM SECURE   │
    │  Buzzer beeps    │        │  Buzzer OFF           │
    └─────────┬────────┘        └──────────┬────────────┘
              └────────────────────────────┘
                       Loop forever
```

---

## 📈 Possible Upgrades

| Upgrade | How |
|---|---|
| **Email / SMS alert** | Add an ESP8266/ESP32 and use MQTT or IFTTT webhooks |
| **Timestamp on LCD** | Add a DS3231 RTC module over I2C |
| **Multiple zones** | Add more PIR sensors on additional digital pins |
| **Log to SD card** | Use an SD card module on the SPI pins |
| **Battery backup** | 9V battery with a power switch on the barrel jack |

---

## 🐛 Troubleshooting

See [`docs/TROUBLESHOOTING.md`](docs/TROUBLESHOOTING.md) for a full list of issues and fixes, including:

- LCD blank → I2C address mismatch (`0x27` vs `0x3F`)
- False PIR triggers → sensitivity / heat-source interference
- Silent buzzer → active vs passive buzzer difference
- Upload failures → CH340 driver for clone boards

---

## 📜 License

MIT License — see [LICENSE](LICENSE) for details.  
Free to use, modify, and share. Attribution appreciated.

---

## 🙏 Acknowledgements

- `LiquidCrystal_I2C` library — Frank de Brabander
- HC-SR501 datasheet — Senba Sensing Technology
- Arduino community documentation

---

> Built with curiosity, jumper wires, and too much coffee. ☕
