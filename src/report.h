// What the computer receives: five buttons, 16-bit movement and a wheel. Pure logic: tested on the host.
//
// The sensor is read more often than Bluetooth can send, so movement adds up here until the next report.
#pragma once
#include <cstdint>

constexpr uint8_t kMouseReportId = 1;

constexpr uint8_t kMouseDescriptor[] = {
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x02,        // Usage (Mouse)
    0xA1, 0x01,        // Collection (Application)
    0x85, kMouseReportId,
    0x09, 0x01,        //   Usage (Pointer)
    0xA1, 0x00,        //   Collection (Physical)
    0x05, 0x09,        //     Usage Page (Button)
    0x19, 0x01, 0x29, 0x05,  // Buttons 1 to 5
    0x15, 0x00, 0x25, 0x01,
    0x75, 0x01, 0x95, 0x05, 0x81, 0x02,  // five bits
    0x75, 0x03, 0x95, 0x01, 0x81, 0x03,  // three spare bits
    0x05, 0x01,        //     Usage Page (Generic Desktop)
    0x09, 0x30, 0x09, 0x31,              // X, Y
    0x16, 0x01, 0x80, 0x26, 0xFF, 0x7F,  // -32767 to 32767
    0x75, 0x10, 0x95, 0x02, 0x81, 0x06,  // two 16-bit relative values
    0x09, 0x38,        //     Wheel
    0x15, 0x81, 0x25, 0x7F,              // -127 to 127
    0x75, 0x08, 0x95, 0x01, 0x81, 0x06,
    0xC0, 0xC0,
};

class MouseReport {
 public:
  static constexpr int kSize = 6;  // without the report ID, which Bluetooth sends separately

  void move(int dx, int dy) { x_ += dx; y_ += dy; }
  void scroll(int clicks) { wheel_ += clicks; }
  void setButtons(uint8_t mask) {
    clicked_ |= mask & ~buttons_;
    buttons_ = mask;
  }
  // Forget everything that hasn't been sent.
  void reset() { *this = MouseReport(); }

  // Fills the next report. False when there is nothing new to send.
  bool take(uint8_t* out) {
    // A button pressed and released since the last report is shown as pressed once, then released.
    const uint8_t buttons = buttons_ | clicked_;
    if (!x_ && !y_ && !wheel_ && buttons == sentButtons_) {
      clicked_ = 0;
      return false;
    }
    const int x = part(x_, 32767), y = part(y_, 32767), w = part(wheel_, 127);
    out[0] = buttons;
    out[1] = x & 0xFF; out[2] = (x >> 8) & 0xFF;
    out[3] = y & 0xFF; out[4] = (y >> 8) & 0xFF;
    out[5] = w & 0xFF;
    sentButtons_ = buttons;
    clicked_ = 0;
    return true;
  }

 private:
  // Takes what fits in one report and leaves the rest for the next.
  static int part(int32_t& total, int32_t limit) {
    const int32_t p = total > limit ? limit : total < -limit ? -limit : total;
    total -= p;
    return p;
  }
  int32_t x_ = 0, y_ = 0, wheel_ = 0;
  uint8_t buttons_ = 0, clicked_ = 0, sentButtons_ = 0;
};
