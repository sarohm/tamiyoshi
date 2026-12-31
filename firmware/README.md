# Tamalulli · טמלולי

Tamalulli is the pocket version of [Tamiyoshi](../README.md), for the Waveshare **ESP32-S3-Touch-LCD-1.28** (240×240 round touch screen, motion sensor). It needs no internet and no extra libraries.

- `tamiyoshi/pet.h`: the pet itself, its life rules and its drawings, in plain C++ with no hardware calls.
- `tamiyoshi/tamiyoshi.ino`: screen, touch, motion sensor and saving.
- `sim/sim.cpp`: runs the pet on a computer, checks it and writes every screen as a picture.

## How it works

The screen is the pet's body: it fills the glass, looks at your finger, and leans when you tilt it. Its room only shows now and then. Colours follow its mood.

- **Swipe** to pick an animal, tap to choose it, then **rub** the egg to warm it.
- **Stroke** it to calm and cheer it up, rub quickly to **tickle** it, **hold** it for a hug. A tired pet falls asleep in a hug.
- **Tap** its nose, eyes, belly or head for different answers. Too much poking annoys it, and **shaking** makes it dizzy.
- **Drag** food to its mouth and medicine to its body, and **rub** dirt off.
- What it wants hangs beside its head: tap that, or open the ring of actions with the small button at the bottom. Play offers a jumping game at home and a trip to the moon, where Snir is there half the time.

It speaks English; set `english = false` in `pet.h` for Hebrew. A new wish pulses the screen, because the board has no speaker. After a minute without a touch the screen dims.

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
