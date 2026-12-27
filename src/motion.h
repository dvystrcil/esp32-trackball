// Turns the PMW3610's motion burst into a signed movement. Pure logic: tested on the host.
#pragma once
#include <cstdint>

struct Motion {
  bool moved;
  int16_t dx, dy;
};

inline int16_t signExtend12(uint16_t v) { return static_cast<int16_t>((v ^ 0x800) - 0x800); }

// burst: MOTION, DELTA_X_L, DELTA_Y_L, DELTA_XY_H. The last byte holds X's top 4 bits, then Y's.
inline Motion decodeMotion(const uint8_t* burst) {
  if (!(burst[0] & 0x80)) return {false, 0, 0};
  return {true, signExtend12(((burst[3] & 0xF0) << 4) | burst[1]),
          signExtend12(((burst[3] & 0x0F) << 8) | burst[2])};
}
