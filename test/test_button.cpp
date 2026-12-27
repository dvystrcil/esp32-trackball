#include "check.h"
#include "button.h"

int main() {
  Button b;  // 10 ms lock-out
  CHECK(!b.update(false, 0));
  CHECK(b.update(true, 100));    // a press counts at once: no added delay
  CHECK(b.update(false, 102));   // contact bounce
  CHECK(b.update(true, 104));
  CHECK(b.update(true, 200));
  CHECK(!b.update(false, 300));  // a release too
  CHECK(!b.update(true, 303));   // bounce on release must not click again
  CHECK(!b.update(false, 306));
  CHECK(b.update(true, 311));    // a fast second click still counts

  Button w;                      // the millisecond counter wraps after 49.7 days
  CHECK(w.update(true, 0xFFFFFFFEu));
  CHECK(w.update(false, 0x00000003u));
  CHECK(!w.update(false, 0x00000009u));
  return finish("button");
}
