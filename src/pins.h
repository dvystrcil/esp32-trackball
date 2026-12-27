// Every wire, in one place. The pins avoid the ones the ESP32 reads while it starts (0, 2, 5, 12, 15) and
// the input-only ones without a pull-up (34 to 39).
#pragma once

// Sensor breakout, all on the board's 3V3/GND side.
constexpr int kPinSclk = 18;
constexpr int kPinSdio = 23;
constexpr int kPinNcs = 19;
constexpr int kPinMotion = 21;  // low when the ball has moved

// Buttons connect the pin to GND, all on the VIN/GND side. The order is the order the computer expects.
constexpr int kButtonPins[] = {32, 33, 25, 26, 27};  // left, right, middle, back, forward

// Wheel encoder: its middle pin goes to GND.
constexpr int kPinWheelA = 14;
constexpr int kPinWheelB = 13;
