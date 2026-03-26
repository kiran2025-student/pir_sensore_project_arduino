# Troubleshooting Guide

## LCD Shows Nothing / Blank Screen

**Cause:** Wrong I2C address.  
**Fix:** Most I2C backpacks use `0x27`. Some use `0x3F`. Run an I2C scanner sketch to find yours:

```cpp
#include <Wire.h>
void setup() {
  Wire.begin();
  Serial.begin(9600);
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0)
      Serial.println(addr, HEX);  // found device
  }
}
void loop() {}
```

Then update this line in the main sketch:
```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);  // ← change 0x27 to your address
```

---

## PIR Triggers Immediately on Power-On

**Cause:** Sensor hasn't stabilised yet.  
**Fix:** The warm-up delay (`WARMUP_MS`) is set to 30 000 ms. Increase it to `60000` (60 s) for better calibration — especially in a new environment.

---

## PIR Triggers with No One Around (False Positives)

**Cause:** Sensitivity too high, or heat sources nearby (AC vents, sunlight, pets).  
**Fix:**
- Turn the `Sx` (sensitivity) potentiometer counter-clockwise to reduce range.
- Angle the sensor away from heat sources.
- Increase the `Tx` (time delay) pot to extend how long it stays triggered.

---

## Buzzer Makes No Sound

**Cause:** Wrong buzzer type.  
**Fix:** This sketch uses `tone()`, which only works with a **passive buzzer**.  
If you have an **active buzzer**, replace:
```cpp
tone(BUZZER, BUZZ_FREQ);
```
with:
```cpp
digitalWrite(BUZZER, HIGH);
```
and replace `noTone(BUZZER)` with `digitalWrite(BUZZER, LOW)`.

---

## LEDs Don't Light Up

**Cause:** Missing resistor, reversed polarity, or wrong pin.  
**Fix:**
- The longer leg (anode/+) connects to the Arduino pin through a 220Ω resistor.
- The shorter leg (cathode/–) connects to GND.
- Confirm you're using Pins 3 (green) and 4 (red).

---

## Serial Monitor Shows Garbage Characters

**Cause:** Baud rate mismatch.  
**Fix:** In the Arduino IDE Serial Monitor, set the baud rate dropdown to **9600**.

---

## Upload Fails / Port Not Found

**Cause:** Driver not installed or wrong COM port selected.  
**Fix:**
- Install CH340 driver if using a clone Nano.
- Windows: check Device Manager for the correct COM port.
- Linux/macOS: use `/dev/ttyUSB0` or `/dev/cu.usbserial-*`.
