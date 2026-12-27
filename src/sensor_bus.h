// The PMW3610's 3-wire bus: one data wire, used in both directions. It idles with the clock high; both sides
// change data on the falling edge and read it on the rising edge (SPI mode 3).
//
// The public datasheet gives a 2 MHz clock limit but no pauses between bytes. The pauses here are careful
// guesses, to be checked on the bench.
#pragma once
#include <Arduino.h>
#include "pins.h"

class SensorBus {
 public:
  void begin() {
    pinMode(kPinNcs, OUTPUT);
    digitalWrite(kPinNcs, HIGH);
    pinMode(kPinSclk, OUTPUT);
    digitalWrite(kPinSclk, HIGH);
    pinMode(kPinSdio, INPUT);
    pinMode(kPinMotion, INPUT_PULLUP);
  }
  bool motionWaiting() const { return digitalRead(kPinMotion) == LOW; }

  void write(uint8_t reg, uint8_t value) {
    select(true);
    sendByte(reg | 0x80);
    sendByte(value);
    delayMicroseconds(10);
    select(false);
    delayMicroseconds(30);
  }
  void read(uint8_t reg, uint8_t* out, uint8_t n) {
    select(true);
    sendByte(reg & 0x7F);
    pinMode(kPinSdio, INPUT);  // let go of the wire before the chip answers
    delayMicroseconds(5);
    for (uint8_t i = 0; i < n; i++) out[i] = readByte();
    select(false);
    delayMicroseconds(2);
  }
  void delayUs(uint32_t us) {
    if (us >= 1000) delay((us + 999) / 1000);
    else delayMicroseconds(us);
  }

 private:
  void select(bool on) {
    digitalWrite(kPinNcs, on ? LOW : HIGH);
    delayMicroseconds(1);
  }
  void sendByte(uint8_t v) {
    pinMode(kPinSdio, OUTPUT);
    for (int bit = 7; bit >= 0; bit--) {
      digitalWrite(kPinSclk, LOW);
      digitalWrite(kPinSdio, (v >> bit) & 1);
      delayMicroseconds(1);
      digitalWrite(kPinSclk, HIGH);
      delayMicroseconds(1);
    }
  }
  uint8_t readByte() {
    uint8_t v = 0;
    for (int bit = 7; bit >= 0; bit--) {
      digitalWrite(kPinSclk, LOW);
      delayMicroseconds(1);
      digitalWrite(kPinSclk, HIGH);
      v |= digitalRead(kPinSdio) << bit;
      delayMicroseconds(1);
    }
    return v;
  }
};
