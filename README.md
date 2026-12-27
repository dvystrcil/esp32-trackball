# ESP32 trackball

A thumb-operated Bluetooth trackball that you can print and build: an ESP-WROOM-32 board, a PMW3610 sensor and a 34 mm ball.

**Status: firmware written, nothing built yet.** The logic is tested on a computer and the firmware compiles. It hasn't
run on a board with a sensor, and there is no shell to print.

| Stage | State |
|---|---|
| 1. [Bench test](docs/bench-test.md): bare board, sensor and ball | waiting for [parts](docs/parts-list.md) |
| 2. Ball cup: bearings and sensor distance, in three clearances | not started |
| 3. Shell, in FreeCAD | not started |
| 4. Two weeks as the only mouse on the desk | not started |

**The cable only brings power.** This ESP32 has no USB device port, so the computer sees a Bluetooth mouse. A computer
that doesn't allow Bluetooth can't use it.

## Build and test

```sh
test/run.sh                  # the logic, on your computer: needs only g++
pio run                      # the firmware: needs PlatformIO
pio run --target upload
```

| File | What it does |
|---|---|
| `src/main.cpp` | puts it together; pointer speed and direction are at the top |
| `src/pins.h` | every wire |
| `src/pmw3610.h`, `src/sensor_bus.h` | the sensor, and the three wires to it |
| `src/report.h` | what the computer receives |
| `src/button.h`, `src/wheel.h` | clicks and scrolling |

## Licence

Firmware: [MIT](LICENSE). Models in `cad/`, and the scripts that build them: [CC BY-NC 4.0](LICENSES/CC-BY-NC-4.0.txt).
The sensor's start-up sequence follows [Zephyr's driver](https://github.com/zephyrproject-rtos/zephyr/blob/main/drivers/input/input_pmw3610.c) (Apache-2.0).

Not made or endorsed by Microsoft.
