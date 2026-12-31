// Runs the pet on a computer and writes each screen as a picture: ./sim <output folder>
// ./sim <output folder> random <seed> presses the screen at random instead.
#include <cstdlib>
#include <string>
#include "../tamiyoshi/pet.h"
static Tamiyoshi t; static uint32_t clk = 0; static std::string dir; static int bugs = 0;
static uint32_t seed = 7; static uint32_t rnd() { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static void run(float s) { for (uint32_t end = clk + s * 1000; clk < end;) t.frame(clk += 33); }
static void shot(const char *name) {
  FILE *f = fopen((dir + "/" + name + ".ppm").c_str(), "wb"); fprintf(f, "P6 240 240 255\n");
  for (int i = 0; i < 57600; i++) { int x = i % 240 - 120, y = i / 240 - 120; uint8_t c[3] = {12,12,12}; if (x*x + y*y < 14400) memcpy(c, t.rgb[t.fb[i]], 3); fwrite(c, 1, 3, f); }
  fclose(f);
}
static void check(bool ok, const char *what) { printf("%s %s\n", ok ? "ok  " : "FAIL", what); if (!ok) bugs++; }
static void tap(int x, int y) { t.touch(true, x, y); run(.08); t.touch(false, x, y); run(.04); }
static int px_ = 0, py_ = 0;
static void move(int x, int y, float s) { int n = s / .033f; if (n < 1) n = 1; int a = px_, b = py_; for (int i = 1; i <= n; i++) { t.touch(true, a + (x - a) * i / n, b + (y - b) * i / n); t.frame(clk += 33); } px_ = x; py_ = y; }
static void down(int x, int y) { px_ = x; py_ = y; t.touch(true, x, y); run(.04); }
static void up() { t.touch(false, px_, py_); run(.04); }
static void act(int i, int n = 6) { tap(120, 226); float a = i * 2 * M_PI / n - M_PI / 2; tap(120 + cosf(a) * 89, 120 + sinf(a) * 89); }
static void ready() { t.p.food = t.p.fun = t.p.energy = 70; t.p.health = 100; t.p.sick = false; t.p.poopIn = 2 * H; t.p.holding = 0; t.p.dirt = 0; t.p.poop = 0; t.p.anger = 0; t.p.sinceOut = 0; }
static void calm() { up(); run(4); ready(); run(1.5); }
static int randomly(int s) { // nothing may crash and values must stay in range
  seed = s; t.speedup = 60; t.english = s % 2; t.begin(nullptr, 0); int x = 120, y = 120; bool d = false;
  for (int i = 0; i < 12000; i++) {
    if (rnd() % 6 == 0) d = !d; if (!d || rnd() % 20 == 0) { x = rnd() % 240; y = rnd() % 240; } else { x = (x + 240 + (int)(rnd() % 41) - 20) % 240; y = (y + 240 + (int)(rnd() % 41) - 20) % 240; }
    t.touch(d, x, y); if (rnd() % 200 == 0) t.shaken(); t.lean(rnd() % 3 - 1.f, rnd() % 3 - 1.f); t.frame(clk += rnd() % 200); const Pet &p = t.p;
    if (!(p.food >= 0 && p.food <= 100 && p.fun >= 0 && p.fun <= 100 && p.energy >= 0 && p.energy <= 100 && p.health >= 0 && p.health <= 100 && p.dirt >= 0 && p.anger >= 0 && p.anger <= 100 && p.stage <= GONE)) { check(false, "range"); return 1; }
  }
  check(true, "12000 random finger moves"); check(!t.cutOff, "every sentence fits"); return bugs;
}
int main(int n, char **v) {
  setbuf(stdout, nullptr); dir = v[1]; t.rnd32 = rnd; if (n > 3) return randomly(atoi(v[3]));
  t.begin(nullptr, 0); run(1); shot("01-chick"); down(180, 120); move(60, 120, .2); up(); run(1); check(t.p.kind == CAT && t.p.stage == CHOOSE, "a swipe shows the next animal"); shot("02-cat");
  tap(225, 150); run(1); shot("03-rabbit"); check(t.p.kind == RABBIT, "the arrow does too"); tap(15, 150); run(1); tap(120, 140); run(1); check(t.p.stage == EGG && t.p.kind == CAT, "a tap picks it"); shot("04-egg");
  down(80, 150); for (int i = 0; i < 4; i++) { move(160, 150, .4); move(80, 150, .4); } shot("05-egg-rub"); for (int i = 0; i < 12 && t.p.stage == EGG; i++) { move(160, 150, .4); move(80, 150, .4); } check(t.p.stage == BABY, "rubbing hatches the egg"); run(.4); shot("06-hatch"); up();
  calm(); run(2); shot("07-idle"); check(!t.roaming(), "it fills the screen by default");
  down(120, 60); move(120, 110, .6); move(120, 60, .6); move(120, 110, .6); check(t.feels() == PETTED, "slow strokes are petting"); shot("08-petted"); calm();
  t.p.anger = 80; down(120, 60); for (int i = 0; i < 6; i++) { move(120, 130, .5); move(120, 60, .5); } check(t.p.anger < 45, "petting calms it"); calm();
  down(90, 170); for (int i = 0; i < 6; i++) { move(150, 170, .12); move(90, 170, .12); } check(t.feels() == TICKLED, "quick rubbing tickles"); shot("09-tickled"); calm();
  t.p.energy = 90; down(120, 120); run(1.5); check(t.feels() == HUGGED && !t.p.asleep, "a long touch is a hug"); shot("10-hug"); run(4); check(!t.p.asleep, "a lively pet stays awake in a hug"); calm();
  t.p.energy = 40; down(120, 120); run(4.2); check(t.p.asleep, "a tired one falls asleep in the hand"); up(); run(3); shot("11-asleep"); down(120, 60); move(120, 120, .5); check(t.p.asleep, "petting does not wake it"); up(); tap(120, 226); check(!t.p.asleep, "the sun wakes it");
  t.p.stage = CHILD; t.p.age = 2 * H; calm(); tap(120, 145); check(t.feels() == NOSE, "nose"); run(.4); shot("13-nose"); calm(); tap(88, 114); check(t.feels() == EYE_LEFT, "eye"); run(.4); shot("14-eye"); calm(); tap(120, 185); check(t.feels() == BELLY, "belly"); calm();
  for (int i = 0; i < 9; i++) { tap(120, 192); run(.3); } run(1.5); shot("16-cross"); check(t.p.anger > 33, "too much poking annoys it"); calm(); t.shaken(); run(.5); shot("17-dizzy"); calm();
  t.p.food = 20; run(1); shot("18-hungry"); run(6); shot("19-hungry-quiet"); tap(192, 50); run(2.8); check(!t.talkingNow(), "it is quiet while being fed"); shot("20-food"); float was = t.p.food; down(120, 200); move(120, 172, .3); run(.4); shot("21-bite"); run(1.6); check(t.p.food > was + 15, "food carried to the mouth is eaten"); calm();
  t.p.dirt = 85; run(1); shot("23-dirty"); down(70, 90); for (int i = 0; i < 9; i++) { move(170, 90 + i * 8, .4); move(70, 94 + i * 8, .4); } check(t.p.dirt < 22, "rubbing cleans it"); up(); calm();
  t.p.poop = 3; run(1); down(40, 180); for (int i = 0; i < 8; i++) { move(60, 200, .15); move(30, 170, .15); } check(t.p.poop == 0, "swept away with a finger"); calm(); t.p.poop = 3; act(2); run(.8); shot("25-broom"); check(!t.p.poop, "the broom works too"); calm();
  t.p.poopIn = 0; run(1); shot("26-toilet-need"); act(4); run(1.8); shot("26b-toilet"); check(t.p.poopIn > H, "toilet"); calm();
  t.p.sick = true; run(1.5); shot("27-sick"); act(5); run(2.6); shot("28-needle"); down(200, 190); move(130, 130, .4); run(.7); check(!t.p.sick, "medicine carried to it heals"); shot("29-ouch"); run(1.8); shot("30-healed"); calm();
  act(5); down(200, 190); move(130, 130, .4); run(1); check(t.p.sick, "needless medicine makes ill"); calm(); act(0); run(.2); tap(120, 226); run(.1); was = t.p.food; run(3); check(t.p.food <= was, "food can be put away"); calm();
  t.p.energy = 10; run(1.5); shot("31-tired"); act(3); run(2.8); shot("32-bed"); run(4); check(t.p.asleep, "bed"); tap(120, 226); calm();
  bool roamed = false; for (int i = 0; i < 160 && !roamed; i++) { ready(); run(1); roamed = t.roaming(); } check(roamed, "now and then it is in its room"); run(1); shot("33-room"); tap(120, 120); run(1); check(!t.roaming(), "a touch calls it back");
  calm(); tap(120, 226); run(.1); shot("34-ring"); tap(120, 120); act(1); run(.1); shot("34b-pick"); tap(172, 118); run(1.2); check(t.playing(), "jump game"); tap(120, 120); run(.2); shot("35-game"); run(12); check(!t.playing(), "the game ends"); calm();
  bool met = false, alone = false; for (int i = 0; i < 12 && !(met && alone); i++) { ready(); act(1); tap(68, 118); run(4.5); if (t.p.friendHere && !met) { met = true; shot("36-meet"); } else if (!t.p.friendHere) alone = true; run(10); shot("37-moon-big"); if (met && !alone) { act(0, 3); run(2); shot("37b-moon-game"); run(18); } ready(); act(2, 3); run(5); check(!t.p.moon, "home again"); } check(met && alone, "Snir is there some of the time");
  for (int k = 0; k < 3; k++) { t.p.kind = k; t.p.stage = ADULT; t.p.age = 80 * H; t.p.crown = true; calm(); while ((clk / 1000) % 30 != 20) run(.5); shot(k == 0 ? "38-chick" : k == 1 ? "39-cat" : "40-rabbit"); if (k == 0) { while ((clk / 1000) % 30 != 28) { ready(); run(.5); } shot("41-close"); } if (k == 1) { t.p.anger = 100; for (int i = 0; i < 20; i++) { t.p.anger = 100; run(.1); } shot("42-furious"); } if (k == 2) { t.p.fun = 0; run(8); shot("43-sad"); } }
  calm(); t.p.energy = 0; t.speedup = 600; run(20); t.speedup = 1; check(t.p.stage == GONE && t.p.cause == 2, "three hours with no energy is the end"); run(1); shot("44-gone"); tap(120, 205); run(.2); check(t.p.stage == CHOOSE, "starting again");
  tap(120, 140); t.speedup = 600; uint32_t from = clk; while (t.p.stage != GONE && clk - from < 300000) run(1); printf("untouched pet lived %.1f hours\n", t.p.age / H); check(!t.cutOff, "every sentence fits");
  return bugs != 0;
}
