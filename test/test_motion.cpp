// Host-side test, no Arduino:  test/run.sh
#include "check.h"
#include "motion.h"

int main() {
  // Bytes in the sensor's burst order: MOTION, DELTA_X_L, DELTA_Y_L, DELTA_XY_H (X high nibble first).
  uint8_t still[4] = {0x00, 0x55, 0x55, 0x00};
  CHECK(!decodeMotion(still).moved);
  CHECK_EQ(decodeMotion(still).dx, 0);

  uint8_t small[4] = {0x80, 5, 7, 0x00};
  CHECK(decodeMotion(small).moved);
  CHECK_EQ(decodeMotion(small).dx, 5);
  CHECK_EQ(decodeMotion(small).dy, 7);

  uint8_t negative[4] = {0x80, 0xFF, 0xFE, 0xFF};
  CHECK_EQ(decodeMotion(negative).dx, -1);
  CHECK_EQ(decodeMotion(negative).dy, -2);

  // The axes must not swap high nibbles: X = 0x7FF (largest), Y = 0x800 (smallest).
  uint8_t extremes[4] = {0x80, 0xFF, 0x00, 0x78};
  CHECK_EQ(decodeMotion(extremes).dx, 2047);
  CHECK_EQ(decodeMotion(extremes).dy, -2048);
  return finish("motion");
}
