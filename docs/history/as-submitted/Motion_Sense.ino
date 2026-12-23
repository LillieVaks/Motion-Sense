// Motion_Sense Rev G: ATmega328P-PU at 16 MHz, Arduino Uno pin aliases.
// This is a Rev G integration implementation, not the archived October sketch.
#include <Arduino.h>
#include <LiquidCrystal.h>
#include <stdio.h>
#include "Counter.h"

constexpr uint8_t LCD_RS=2, LCD_E=3, LCD_D4=4, LCD_D5=5, LCD_D6=6, LCD_D7=7;
constexpr uint8_t OUT_TRIG=8, OUT_ECHO=9, IN_TRIG=A0, IN_ECHO=A1;
constexpr uint8_t BTN_UP=A2, BTN_DOWN=A3, LED_GRN=A4, LED_RED=A5;
constexpr uint16_t enterCm=45, releaseCm=55;  // calibrate against actual doorway
constexpr uint32_t pingGapMs=60, echoTimeoutUs=25000, ledDurationMs=2000;

LiquidCrystal lcd(LCD_RS, LCD_E, LCD_D4, LCD_D5, LCD_D6, LCD_D7);
Counter counter;
Zone outsideZone, insideZone;
DebouncedButton upButton, downButton;
uint32_t lastPing=0, indicatedAt=0;
bool nextOutside=true, indicatorActive=false;
uint16_t displayed=65535;
uint8_t pairs=0;

bool measureZone(uint8_t trig, uint8_t echo, bool wasActive) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  unsigned long duration = pulseIn(echo, HIGH, echoTimeoutUs);
  if (duration == 0) return false; // no return; range/wiring must be validated
  uint16_t cm = (duration + 29UL) / 58UL;
  if (cm < 2) return wasActive; // below module's specified range
  return cm <= (wasActive ? releaseCm : enterCm);
}

void showCount() {
  if (displayed == counter.count()) return;
  displayed = counter.count();
  char line[17];
  snprintf(line, sizeof(line), "Count: %-9u", (unsigned)displayed);
  lcd.setCursor(0,1);
  lcd.print(line);
}

void indicate(Passage direction, uint32_t now) {
  if (direction == Passage::None) return;
  digitalWrite(LED_GRN, direction == Passage::Enter ? HIGH : LOW);
  digitalWrite(LED_RED, direction == Passage::Exit ? HIGH : LOW);
  indicatedAt = now;
  indicatorActive = true;
}

void setup() {
  const uint8_t outputs[] = {OUT_TRIG, IN_TRIG, LED_GRN, LED_RED};
  for (uint8_t pin : outputs) { digitalWrite(pin, LOW); pinMode(pin, OUTPUT); }
  pinMode(OUT_ECHO, INPUT); pinMode(IN_ECHO, INPUT);
  pinMode(BTN_UP, INPUT); pinMode(BTN_DOWN, INPUT); // physical 10k pullups
  lcd.begin(16,2);
  lcd.setCursor(0,0); lcd.print("Motion_Sense Occupancy ");
  showCount();
}

void loop() {
  uint32_t now = millis();
  bool up = upButton.update(digitalRead(BTN_UP)==LOW, now);
  bool down = downButton.update(digitalRead(BTN_DOWN)==LOW, now);
  // Ignore overlapping presses (including a second button held).
  if (up && digitalRead(BTN_DOWN)==HIGH) counter.increment();
  if (down && digitalRead(BTN_UP)==HIGH) counter.decrement();

  if ((uint32_t)(now-lastPing) >= pingGapMs) {
    lastPing=now;
    if (nextOutside) outsideZone.update(measureZone(OUT_TRIG, OUT_ECHO, outsideZone.active()));
    else {
      insideZone.update(measureZone(IN_TRIG, IN_ECHO, insideZone.active()));
      // Two full pairs before arming, so startup obstruction is observed.
      if (pairs < 2) ++pairs;
      if (pairs >= 2) indicate(counter.update(outsideZone.active(), insideZone.active(), millis()), millis());
    }
    nextOutside = !nextOutside;
  }
  now=millis();
  if (indicatorActive && (uint32_t)(now-indicatedAt) >= ledDurationMs) {
    digitalWrite(LED_GRN,LOW); digitalWrite(LED_RED,LOW); indicatorActive=false;
  }
  showCount();
}
