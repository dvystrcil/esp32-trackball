# Bench test

The goal: move the pointer of a real computer with a bare board, a sensor and a ball. No printed parts.

## Wiring

**CAUTION: Never connect the sensor to VIN or 5 V. It is a 3.3 V part, and 5 V destroys it.**

| Sensor pin | ESP32 pin |
|---|---|
| VIN | 3V3 |
| GND | GND |
| SDIO | D23 |
| SCLK | D18 |
| nCS | D19 |
| MOTION | D21 |

A button connects its pin to GND: left D32, right D33, middle D25, back D26, forward D27.
A wheel encoder connects its middle pin to GND, and the other two to D14 and D13. Both are optional here. A short
wire from D32 to GND works as a left click.

## Steps

1. Disconnect the USB cable.
2. Connect the six sensor wires.
3. Connect the USB cable.
4. Run `pio run --target upload`. If two boards are connected, add `--upload-port /dev/ttyUSB0`.
5. Run `pio device monitor`.
6. Press the EN button on the board, and read the first lines.
7. Pair the computer with **ESP32 Trackball**.
8. Hold the ball 2.4 mm from the lens, and turn it.

## What the first line means

| Line | Meaning |
|---|---|
| `sensor: ok, product ID 0x3E` | the wiring is right |
| `product ID 0x00` | SDIO is low, or not connected |
| `product ID 0xFF` | SDIO is stuck high: check nCS and SCLK |
| `failed its start-up test` | the right chip, but check its 3V3 supply |

The firmware tries the sensor again every 2 seconds, so you can see a repaired wire without a restart.

## What to write down

- [ ] The pointer follows the ball in both directions. If one is reversed, change `kInvertX` or `kInvertY` in `src/main.cpp`.
- [ ] The nearest and farthest distance at which it still tracks. The datasheet says 2.2 to 2.6 mm.
- [ ] A fast flick doesn't skip. The datasheet's limit is 30 inches a second, about 7 turns of a 34 mm ball.
- [ ] It still works after 10 minutes without a touch, and after the computer sleeps.
- [ ] Whether the 38 mm ball from the Microsoft trackball tracks too.
