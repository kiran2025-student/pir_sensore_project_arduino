/*
 * ================================================================
 *  PIR Security System
 * ================================================================
 *  Description : Motion-triggered alarm using a PIR sensor,
 *                16x2 I2C LCD, dual LEDs, and a passive buzzer.
 *
 *  Board       : Arduino Uno / Nano
 *  Author      : <Your Name>
 *  Version     : 1.0.0
 *  Date        : 2026
 *  License     : MIT
 *
 *  Pin Map:
 *    PIR OUT   → D2
 *    Green LED → D3  (via 220Ω)
 *    Red LED   → D4  (via 220Ω)
 *    Buzzer    → D8  (passive)
 *    LCD SDA   → A4
 *    LCD SCL   → A5
 *
 *  Libraries:
 *    Wire.h             – built-in
 *    LiquidCrystal_I2C  – Frank de Brabander (Library Manager)
 * ================================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ── Pin Definitions ──────────────────────────────────────────
#define PIR_PIN    2
#define GREEN_LED  3
#define RED_LED    4
#define BUZZER     8

// ── Constants ────────────────────────────────────────────────
#define WARMUP_MS       30000   // PIR stabilisation time (30 s)
#define BUZZ_FREQ       1000    // Alarm tone frequency (Hz)
#define BUZZ_ON_MS      500     // Buzzer ON duration per cycle
#define BUZZ_OFF_MS     500     // Buzzer OFF duration per cycle

// ── LCD: address 0x27, 16 cols, 2 rows ───────────────────────
// If the display is blank, try address 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ── State ────────────────────────────────────────────────────
bool lastMotionState = false;

// ================================================================
void setup() {
  pinMode(PIR_PIN,   INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED,   OUTPUT);
  pinMode(BUZZER,    OUTPUT);

  Serial.begin(9600);
  Serial.println(F("PIR Security System – Initialising..."));

  lcd.init();
  lcd.backlight();

  // ── Warm-Up Screen ──
  lcd.setCursor(0, 0);
  lcd.print(F("System Booting.."));
  lcd.setCursor(0, 1);
  lcd.print(F("Please wait...  "));

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED,   LOW);

  delay(WARMUP_MS);

  lcd.clear();
  Serial.println(F("System Ready."));
}

// ================================================================
void loop() {
  bool motionDetected = digitalRead(PIR_PIN);

  if (motionDetected) {
    handleAlert();
  } else {
    handleSecure();
  }

  lastMotionState = motionDetected;
}

// ── Alert State ─────────────────────────────────────────────
void handleAlert() {
  digitalWrite(RED_LED,   HIGH);
  digitalWrite(GREEN_LED, LOW);

  lcd.setCursor(0, 0);
  lcd.print(F("  !! INTRUDER !! "));
  lcd.setCursor(0, 1);
  lcd.print(F("  ** ALERT **   "));

  tone(BUZZER, BUZZ_FREQ);
  delay(BUZZ_ON_MS);
  noTone(BUZZER);
  delay(BUZZ_OFF_MS);

  if (!lastMotionState) {   // log only on state change
    Serial.println(F("[ALERT] Motion detected!"));
  }
}

// ── Secure State ─────────────────────────────────────────────
void handleSecure() {
  digitalWrite(RED_LED,   LOW);
  digitalWrite(GREEN_LED, HIGH);
  noTone(BUZZER);

  lcd.setCursor(0, 0);
  lcd.print(F(" SYSTEM SECURE  "));
  lcd.setCursor(0, 1);
  lcd.print(F("Scan: Active    "));

  if (lastMotionState) {    // log only on state change
    Serial.println(F("[INFO]  Area clear. System secure."));
  }

  delay(1000);
}
