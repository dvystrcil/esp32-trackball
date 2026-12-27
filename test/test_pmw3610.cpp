#include <cstring>
#include "check.h"
#include "pmw3610.h"

// A stand-in for the chip. It is strict on purpose: settings written while the register clock is off, or on
// the wrong page, are lost. That strictness is our reading of the datasheet and Zephyr's driver, not a
// measurement of a real sensor.
struct FakeChip {
  uint8_t page0[128] = {}, page1[128] = {};
  bool page1Selected = false, clockOn = false, healthy = true;
  int lostWrites = 0;
  uint8_t burst[4] = {};
  FakeChip() { page0[0x00] = 0x3E; page1[0x05] = 0x86; page0[0x11] = 0x01; }

  void write(uint8_t reg, uint8_t v) {
    if (reg == 0x7F) { page1Selected = v == 0xFF; return; }
    if (!page1Selected && reg == 0x41) { clockOn = v == 0xBA; return; }
    if (!page1Selected && reg == 0x3A) { clockOn = false; return; }
    if (!clockOn) { lostWrites++; return; }
    if (page1Selected) { page1[reg] = v; return; }
    page0[reg] = v;
    if (reg == 0x2D && healthy) page0[0x2D] = 0x0F;  // self-test bits come back set
  }
  void read(uint8_t reg, uint8_t* out, uint8_t n) {
    if (reg == 0x12) { std::memcpy(out, burst, n); return; }
    out[0] = page1Selected ? page1[reg] : page0[reg];
  }
  void delayUs(uint32_t) {}
};

int main() {
  {  // a healthy sensor starts, at the resolution asked for
    FakeChip chip; Pmw3610<FakeChip> s(chip);
    CHECK(s.begin(1200) == SensorStatus::Ok);
    CHECK_EQ(chip.page1[0x05] & 0x1F, 6);     // 1200 / 200
    CHECK_EQ(chip.page1[0x05] & 0xE0, 0x80);  // the other bits stay as they were
    CHECK_EQ(chip.lostWrites, 0);
    CHECK(!chip.page1Selected);               // left on page 0, or every later read is wrong
    CHECK(!chip.clockOn);
  }
  {  // a wire that is off reads 0x00 or 0xFF: say so, don't track
    FakeChip chip; chip.page0[0x00] = 0xFF; Pmw3610<FakeChip> s(chip);
    CHECK(s.begin(1200) == SensorStatus::WrongId);
    CHECK_EQ(s.productId(), 0xFF);
  }
  {  // the right chip that fails its own start-up test
    FakeChip chip; chip.healthy = false; Pmw3610<FakeChip> s(chip);
    CHECK(s.begin(1200) == SensorStatus::SelfTestFailed);
  }
  {  // out-of-range resolutions are held to what the chip can do
    FakeChip chip; Pmw3610<FakeChip> s(chip);
    CHECK_EQ(s.begin(1200) == SensorStatus::Ok ? s.setCpi(50) : -1, 200);
    CHECK_EQ(s.setCpi(9999), 3200);
    CHECK_EQ(chip.page1[0x05] & 0x1F, 16);
    CHECK_EQ(s.setCpi(1250), 1200);  // steps of 200
  }
  {  // movement comes through
    FakeChip chip; Pmw3610<FakeChip> s(chip); s.begin(800);
    uint8_t b[4] = {0x80, 0xFF, 3, 0xF0}; std::memcpy(chip.burst, b, 4);
    CHECK_EQ(s.readMotion().dx, -1);
    CHECK_EQ(s.readMotion().dy, 3);
  }
  return finish("pmw3610");
}
