#include "check.h"
#include "wheel.h"

int main() {
  // A mouse encoder has 12 pulses and 24 clicks a turn: two contact changes for each click you feel.
  Wheel w;
  w.update(false, false);
  CHECK_EQ(w.update(true, false), 0);
  CHECK_EQ(w.update(true, true), 1);
  CHECK_EQ(w.update(false, true), 0);
  CHECK_EQ(w.update(false, false), 1);
  CHECK_EQ(w.update(false, true), 0);   // the other way
  CHECK_EQ(w.update(true, true), -1);

  Wheel start;                          // parked with both contacts closed: starting up isn't a scroll
  CHECK_EQ(start.update(true, true), 0);
  CHECK_EQ(start.update(true, true), 0);

  Wheel bounce;                         // one contact chattering goes nowhere
  bounce.update(false, false);
  int sum = 0;
  for (int i = 0; i < 9; i++) { sum += bounce.update(true, false); sum += bounce.update(false, false); }
  CHECK_EQ(sum, 0);
  return finish("wheel");
}
