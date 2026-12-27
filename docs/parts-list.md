# Parts list

Prices were read on 2026-12-27 and will change. "Not read" means the shop page didn't show us one.

## Stage 1: bench test

Buy these first. They prove the electronics before anything is designed around them.

| Part | Quantity | Which one | Price |
|---|---|---|---|
| ESP32 board | 1 | ELEGOO ESP-32, ESP-WROOM-32, USB-C, 30 pins | already here |
| Ball sensor | 1 | [Randware PMW3610 breakout](https://randware.us/products/pmw3610-breakout-board): 23.5 x 31.5 mm, M3 holes at 17.5 x 25.5 mm, LM18-LSI lens fitted | $25.00 + $5.62 shipping |
| Ball, 34 mm | 1 | [Perixx PERIPRO-303](https://perixx.com/collections/replacement-trackballs), glossy or matt | from $10.99 |
| Pin header, 1x6, 2.54 mm | 1 | solder it to the sensor board | not read |
| Jumper wires, female to female | 6 | any | not read |

The same sensor board is [on Amazon](https://www.amazon.com/PMW3610-Breakout-Tracking-Interface-31-5x23-5mm/dp/B0GND4S63S)
for $30.00 + $4.99. Its only review there gives 1 star. The lens must be the LM18-LSI: the sensor doesn't track without it.

## Stage 2: ball cup and shell

Don't buy these until the bench test works.

| Part | Quantity | Which one | Note |
|---|---|---|---|
| Ceramic balls, 2.5 mm, ZrO2, grade G5 | 3, and spares | sold in packs of 10 to 100 | the 34 mm ball slides on these |
| Mouse switch | 5 | Omron D2FC-F-7N, 12.8 x 5.8 mm | left, right, middle, back, forward |
| Mouse wheel encoder, 11 mm | 1 | TTC, 24 clicks | the height may change with the shell |
| Screws, M3 | to be decided | | 4 for the sensor board, the rest with the shell |

## Why these

- **PMW3610, not PMW3360:** it needs no firmware file from the sensor's maker, so everything here can be open source.
- **34 mm ball:** it is a current size with several makers. The Microsoft Trackball Optical's 38 mm ball is no longer
  made. The ball size will be a parameter of the model, so a 38 mm version stays possible.
