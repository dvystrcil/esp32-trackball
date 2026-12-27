#include "check.h"
#include "report.h"

int main() {
  MouseReport r;
  uint8_t out[MouseReport::kSize];
  CHECK(!r.take(out));             // nothing happened: send nothing

  r.move(3, -2); r.move(4, -5);    // two sensor readings between two radio slots add up
  CHECK(r.take(out));
  CHECK_EQ(out[0], 0);
  CHECK_EQ((int16_t)(out[1] | out[2] << 8), 7);
  CHECK_EQ((int16_t)(out[3] | out[4] << 8), -7);
  CHECK(!r.take(out));             // sent once

  r.setButtons(0b00001);           // a click without movement
  CHECK(r.take(out)); CHECK_EQ(out[0], 1); CHECK_EQ(out[1], 0);
  r.setButtons(0b00001);
  CHECK(!r.take(out));             // holding it isn't news
  r.setButtons(0);
  CHECK(r.take(out)); CHECK_EQ(out[0], 0);

  r.setButtons(1); r.setButtons(0);  // a click shorter than one radio slot must still arrive
  CHECK(r.take(out)); CHECK_EQ(out[0], 1);
  CHECK(r.take(out)); CHECK_EQ(out[0], 0);
  CHECK(!r.take(out));

  r.scroll(1); r.scroll(1); r.scroll(-1);
  CHECK(r.take(out)); CHECK_EQ((int8_t)out[5], 1);

  for (int i = 0; i < 20; i++) r.move(2047, 0);  // a stalled link: 40940 counts, more than a report holds
  CHECK(r.take(out)); CHECK_EQ((int16_t)(out[1] | out[2] << 8), 32767);
  CHECK(r.take(out)); CHECK_EQ((int16_t)(out[1] | out[2] << 8), 40940 - 32767);

  r.move(500, 500); r.scroll(3); r.setButtons(1);
  r.reset();                       // after a reconnect the pointer must not jump, nor a button stick
  CHECK(!r.take(out));

  // The descriptor tells the computer how to read those bytes; its field sizes must add up to them.
  int bits = 0, size = 0, count = 0;
  for (unsigned i = 0; i < sizeof kMouseDescriptor;) {
    const uint8_t tag = kMouseDescriptor[i]; const int n = (tag & 3) == 3 ? 4 : (tag & 3);
    const uint8_t v = n ? kMouseDescriptor[i + 1] : 0;
    if ((tag & 0xFC) == 0x74) size = v;
    if ((tag & 0xFC) == 0x94) count = v;
    if ((tag & 0xFC) == 0x80) bits += size * count;
    i += 1 + n;
  }
  CHECK_EQ(bits, 8 * MouseReport::kSize);
  return finish("report");
}
