// Driver for the PixArt PMW3610 ball sensor. It needs no firmware upload, unlike the PMW3360 and PMW3389.
//
// Registers: the PMW3610DM-SUDU datasheet. The public datasheet has no start-up sequence, so the order and
// values here follow Zephyr's driver (drivers/input/input_pmw3610.c, Apache-2.0, Google LLC).
//
// Bus is anything with write(reg, value), read(reg, out, n) and delayUs(us): the pins on the ESP32, or a
// stand-in chip in test/test_pmw3610.cpp.
#pragma once
#include <cstdint>
#include "motion.h"

enum class SensorStatus { Ok, WrongId, SelfTestFailed };

template <class Bus>
class Pmw3610 {
 public:
  static constexpr uint8_t kProductId = 0x3E;
  static constexpr uint16_t kCpiStep = 200, kCpiMax = 3200;

  explicit Pmw3610(Bus& bus) : bus_(bus) {}

  SensorStatus begin(uint16_t cpi) {
    bus_.write(kPowerUpReset, 0x5A);
    bus_.delayUs(10000);
    id_ = readReg(kProdId);
    if (id_ != kProductId) return SensorStatus::WrongId;

    clock(true);
    bus_.write(kObservation1, 0);
    bus_.delayUs(10000);
    if ((readReg(kObservation1) & 0x0F) != 0x0F) {
      clock(false);
      return SensorStatus::SelfTestFailed;
    }
    for (uint8_t reg = 0x02; reg <= 0x05; reg++) readReg(reg);  // drop movement from before the reset
    bus_.write(kPerformance, 0x0D);
    bus_.write(kRunDownshift, 0x04);
    bus_.write(kRest1Rate, 0x04);
    bus_.write(kRest1Downshift, 0x0F);
    clock(false);

    setCpi(cpi);
    return SensorStatus::Ok;
  }

  // Returns the resolution really set: a multiple of 200, from 200 to 3200.
  uint16_t setCpi(uint16_t cpi) {
    if (cpi < kCpiStep) cpi = kCpiStep;
    if (cpi > kCpiMax) cpi = kCpiMax;
    const uint8_t steps = cpi / kCpiStep;
    clock(true);
    bus_.write(kPageSelect, 0xFF);
    bus_.write(kResStep, (readReg(kResStep) & ~0x1F) | steps);
    bus_.write(kPageSelect, 0x00);
    clock(false);
    return steps * kCpiStep;
  }

  uint8_t productId() const { return id_; }

  Motion readMotion() {
    uint8_t burst[4];
    bus_.read(kBurstRead, burst, sizeof burst);
    return decodeMotion(burst);
  }

 private:
  static constexpr uint8_t kProdId = 0x00, kPerformance = 0x11, kBurstRead = 0x12, kRunDownshift = 0x1B,
                           kRest1Rate = 0x1C, kRest1Downshift = 0x1D, kObservation1 = 0x2D,
                           kPowerUpReset = 0x3A, kClockOnReq = 0x41, kPageSelect = 0x7F;
  static constexpr uint8_t kResStep = 0x05;  // on page 1; the datasheet lists it as 0x85

  uint8_t readReg(uint8_t reg) {
    uint8_t v = 0;
    bus_.read(reg, &v, 1);
    return v;
  }
  // The chip takes settings only while its register clock is on.
  void clock(bool on) {
    bus_.write(kClockOnReq, on ? 0xBA : 0xB5);
    if (on) bus_.delayUs(300);
  }

  Bus& bus_;
  uint8_t id_ = 0;
};
