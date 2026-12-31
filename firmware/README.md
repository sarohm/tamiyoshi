# Tamiyoshi on a round screen

A pocket version of the pet for the Waveshare **ESP32-S3-Touch-LCD-1.28** (240×240 round touch screen, motion sensor). It needs no internet and no extra libraries.

- `tamiyoshi/pet.h`: the pet itself, its life rules and its drawings, in plain C++ with no hardware calls.
- `tamiyoshi/tamiyoshi.ino`: screen, touch, motion sensor and saving.
- `sim/sim.cpp`: runs the pet on a computer, checks it and writes every screen as a picture.

## How it works

Pick an animal, then tap or shake the egg to warm it. Tap the round button at the bottom for food, play, cleaning, sleep, toilet and medicine; what the pet is asking for blinks. Play offers a jumping game at home and a trip to the moon, where Snir is there half the time. A new wish pulses the screen, because the board has no speaker. After a minute without a touch the screen dims, and the first touch only lights it up.

The pet is saved on the board every minute. The board has no clock, so time stands still while it has no power.

## Upload

Install the `esp32` boards package, connect the board with a USB cable that carries data, then:

```bash
arduino-cli compile --upload -b esp32:esp32:waveshare_esp32s3_touch_lcd_128 -p PORT tamiyoshi
```

`arduino-cli board list` shows the port. If the upload does not start, hold BOOT, press RESET and release BOOT, then try again.

## Test on a computer

```bash
clang++ -std=c++17 -O1 -o /tmp/sim sim/sim.cpp && mkdir -p /tmp/screens && /tmp/sim /tmp/screens
```
