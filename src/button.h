// A button that reports a change at once, then ignores the contact bounce that follows it.
#pragma once
#include <cstdint>

class Button {
 public:
  explicit Button(uint32_t lockoutMs = 10) : lockout_(lockoutMs) {}

  bool update(bool pressed, uint32_t nowMs) {
    if (pressed != state_ && (!changed_ || nowMs - changedAt_ >= lockout_)) {
      state_ = pressed;
      changedAt_ = nowMs;
      changed_ = true;
    }
    return state_;
  }

 private:
  uint32_t lockout_, changedAt_ = 0;
  bool state_ = false, changed_ = false;
};
