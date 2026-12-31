# Tamalulli · טמלולי

Tamalulli is the pocket version of [Tamiyoshi](../README.md), for the Waveshare **ESP32-S3-Touch-LCD-1.28** (240×240 round touch screen, motion sensor). It needs no internet and no extra libraries.

- `tamiyoshi/pet.h`: the pet itself, its life rules and its drawings, in plain C++ with no hardware calls.
- `tamiyoshi/kitchen.h`: how each dish is made.
- `tamiyoshi/naming.h`: the wheel of letters.
- `tamiyoshi/rooms.h`: the rooms, the hospital and getting to know a new pet.
- `tamiyoshi/games.h`: the outings and their games.
- `tamiyoshi/talk.h`: its traits and what it says. `make-talk.js` writes it from the web version.
- `tamiyoshi/tamiyoshi.ino`: screen, touch, motion sensor and saving.
- `sim/sim.cpp`: plays the whole thing on a computer with a pretend finger, checks it and writes every screen as a picture.

## How it works

The screen is the pet's body: it fills the glass, looks at your finger, and leans when you tilt it. Its room only shows now and then. Colours follow its mood. There are no buttons.

**A new pet.** Swipe to pick an animal, tap to choose it, then rub the egg to warm it. Traits go by: swipe right for yes and left for no, until it has five, or shake for a surprise. Then turn the wheel of letters around the rim and touch the pet to add each one: swipe sideways to erase, swipe up when the name is done. (Later, touch the name on the screen that shows how it is doing to change it.) Its favourite food is a secret: cook and try until you find it.

**The pet.** Stroke it to calm it, rub quickly to tickle it, hold it for a hug. Tap its nose, eyes, belly or head for different answers. Too much poking annoys it, and shaking makes it dizzy. After half an hour without a cuddle it asks for one.

**The rims.** Pull in from a side or from the bottom to leaf through its rooms, and touch one to go in. Pull down from the top to see how it is doing. At night, pull the sun up to wake it. What it wants hangs beside its head: tap that to go straight there.

| Room | What to do |
| --- | --- |
| Kitchen | Every dish is made in its own way: stretch, top and bake a pizza, fill a pita, roll and slice sushi, toss pancakes, stir soup, chop a salad. Watch out: burn it, spill it, squash it or pour too much and it is spoiled. Then bring it to its mouth. It only eats its favourite, and the menu remembers what you have tried. |
| Toys | Bricks or jumping. What it builds stays on the floor until you drag the bricks into the box. |
| Bathroom | Drag it to the toilet, or drag the sponge to it and scrub. |
| Bedroom | Drag it to bed. |
| Medicine | Bring the needle to its body. Needless medicine makes it ill. |
| Go out | Choose a place. |

**Outings.** A friend is at each place half the time. Touch the toy in the corner to play.

| Place | Game |
| --- | --- |
| Park | Your finger is a butterfly net. Bees cost time. |
| Beach | It swims after your finger, away from the sharks. |
| Moon | Press to aim, let go to leap over the craters. |
| Skate park | Flick up to jump, and again in the air for a trick. |
| Garden | Keep hitting the ball up. |
| Laser tag | Touch the robots, flick sideways to dodge. |
| Home: jumping | Flick up to jump, down to duck. |
| Home: bricks | Drag to move, tap to turn, flick down to drop, pull up from the bottom to finish. |

A fall at the skate park, the beach or the moon ends in an ambulance. You are the doctor: drag the right cure to each sore spot.

Not carried over from the web version: voices, because the board has no speaker.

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
clang++ -std=c++17 -O2 -Wno-keyword-macro -o /tmp/sim sim/sim.cpp && mkdir -p /tmp/screens && /tmp/sim /tmp/screens
```
