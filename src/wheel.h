// Reads a mouse-wheel encoder: +1 or -1 for each click you feel.
#pragma once
#include <cstdint>

class Wheel {
 public:
  // Contact changes for each click: 2 for a mouse encoder (12 pulses, 24 clicks), often 4 for a panel knob.
  explicit Wheel(int changesPerClick = 2) : perClick_(changesPerClick) {}

  int update(bool a, bool b) {
    const uint8_t now = (a ? 2 : 0) | (b ? 1 : 0);
    if (!started_) {
      started_ = true;
      last_ = now;
      return 0;
    }
    // [before][after]. Forward is 00 10 11 01. A change of both contacts at once has no direction: 0.
    static constexpr int8_t kStep[4][4] = {{0, -1, 1, 0}, {1, 0, 0, -1}, {-1, 0, 0, 1}, {0, 1, -1, 0}};
    count_ += kStep[last_][now];
    last_ = now;
    if (count_ >= perClick_) { count_ -= perClick_; return 1; }
    if (count_ <= -perClick_) { count_ += perClick_; return -1; }
    return 0;
  }

 private:
  int perClick_, count_ = 0;
  uint8_t last_ = 0;
  bool started_ = false;
};
