// Runs the pet on a computer and writes each screen as a picture: ./sim <output folder>
// ./sim <output folder> random <seed> presses the screen at random instead.
#include <cstdlib>
#include <string>
#include "../tamiyoshi/pet.h"
static Tamiyoshi t; static uint32_t clk = 0; static std::string dir; static int bugs = 0;
static uint32_t seed = 7; static uint32_t rnd() { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static void run(float s) { for (uint32_t end = clk + s * 1000; clk < end;) t.frame(clk += 33); }
static void shot(const char *name) {
  static const uint8_t day[3][3] = {{195,207,161},{38,48,28},{143,159,112}}, night[3][3] = {{135,147,110},{38,48,28},{103,117,80}};
  FILE *f = fopen((dir + "/" + name + ".ppm").c_str(), "wb"); fprintf(f, "P6 240 240 255\n");
  for (int i = 0; i < 57600; i++) { int x = i % 240 - 120, y = i / 240 - 120; uint8_t c[3] = {12,12,12}; if (x*x + y*y < 14400) memcpy(c, (t.dark ? night : day)[t.fb[i]], 3); fwrite(c, 1, 3, f); }
  fclose(f);
}
static void check(bool ok, const char *what) { printf("%s %s\n", ok ? "ok  " : "FAIL", what); if (!ok) bugs++; }
static void act(int i, int n = 6) { t.tap(120, 214); run(.1); float a = i * 2 * M_PI / n - M_PI / 2; t.tap(120 + cosf(a) * 89, 120 + sinf(a) * 89); }
static void ready() { t.p.food = t.p.fun = t.p.energy = 70; t.p.health = 100; t.p.sick = false; t.p.poopIn = 2 * H; t.p.holding = 0; t.p.dirt = 0; t.p.poop = 0; t.p.anger = 0; t.p.sinceOut = 0; }
static int randomly(int s) { // nothing may crash and values must stay in range
  seed = s; t.speedup = 60; t.begin(nullptr, 0);
  for (int i = 0; i < 8000; i++) {
    if (rnd() % 3) t.tap(rnd() % 240, rnd() % 240); if (rnd() % 40 == 0) t.shaken(); t.frame(clk += rnd() % 400); const Pet &p = t.p;
    if (!(p.food >= 0 && p.food <= 100 && p.fun >= 0 && p.fun <= 100 && p.energy >= 0 && p.energy <= 100 && p.health >= 0 && p.health <= 100 && p.stage <= GONE)) { check(false, "range"); return 1; }
  }
  check(true, "8000 random touches"); return 0;
}
int main(int n, char **v) {
  setbuf(stdout, nullptr); dir = v[1]; t.rnd32 = rnd; if (n > 3) return randomly(atoi(v[3])); t.begin(nullptr, 0); run(.5); shot("01-choose");
  t.tap(120, 140); run(1); check(t.p.stage == EGG && t.p.kind == CAT, "middle animal is the cat"); shot("02-egg");
  for (int i = 0; i < 5; i++) { t.shaken(); run(.3); } shot("03-egg-warm");
  for (int i = 0; i < 8; i++) { t.tap(120, 120); run(.3); } check(t.p.stage == BABY, "tapping and shaking hatch the egg"); run(.6); shot("04-hatch");
  run(6); ready(); run(.2); shot("05-home"); t.tap(120, 214); run(.1); check(t.where() == RING, "menu opens"); shot("06-ring"); t.tap(120, 120); run(.1); check(t.where() == HOME, "middle closes it");
  t.p.food = 20; run(1); shot("07-hungry"); act(0); run(.5); shot("08-eat"); check(t.p.food > 40, "eating fills"); run(4);
  ready(); t.p.poop = 3; t.p.dirt = 80; run(1); shot("09-dirty"); act(2); run(.8); shot("10-clean"); check(!t.p.poop, "cleaning"); run(4);
  ready(); t.p.poopIn = 0; run(1); shot("11-toilet-need"); act(4); run(1.8); shot("12-toilet"); check(t.p.poopIn > H, "toilet"); run(5);
  ready(); t.p.sick = true; run(1); shot("13-sick"); act(5); run(1.6); shot("14-heal"); check(!t.p.sick, "medicine heals"); run(5);
  ready(); act(5); check(t.p.sick, "needless medicine makes ill"); run(5);
  ready(); t.p.energy = 10; run(1); act(3); run(1.8); shot("15-bed"); run(6); shot("16-asleep"); check(t.dark && t.p.energy > 25, "sleep fills energy"); t.tap(120, 214); run(.3); check(!t.p.asleep, "sun wakes"); run(3);
  ready(); act(1); run(.1); check(t.where() == PICK, "play menu"); shot("17-pick"); t.tap(172, 118); run(1.2); check(t.playing(), "jump game"); t.tap(120, 120); run(.25); shot("18-game"); run(12); 
  check(!t.playing(), "an idle player loses and comes home"); run(3);
  ready(); t.p.stage = CHILD; t.p.age = 2 * H; bool met = false, alone = false; 
  for (int i = 0; i < 12 && !(met && alone); i++) { ready(); act(1); run(.1); t.tap(68, 118); run(4); if (t.p.friendHere && !met) { met = true; shot("19-meet"); run(3); shot("20-moon-friend"); act(0, 3); run(1.5); shot("21-moon-game"); run(16); } else if (!t.p.friendHere && !alone) { alone = true; run(2); shot("22-moon-alone"); t.tap(120, 214); run(.1); shot("23-moon-ring"); t.tap(120, 120); } run(5); act(2, 3); run(4); check(!t.p.moon, "home again"); }
  check(met && alone, "Snir is there some of the time");
  // A simple player that jumps in time should score.
  t.p.stage = ADULT; t.p.age = 80 * H; t.p.crown = true; t.p.kind = RABBIT; ready(); run(3); shot("24-adult"); t.p.anger = 100; t.p.food = 10; run(.5); shot("25-furious");
  for (int k = 0; k < 3; k++) { t.p.kind = k; t.p.asleep = true; run(1); shot(k == 0 ? "26-sleep-chick" : k == 1 ? "27-sleep-cat" : "28-sleep-rabbit"); } t.p.asleep = false;
  ready(); t.p.energy = 0; t.speedup = 600; run(1); t.speedup = 1; run(1); shot("29-spent"); t.speedup = 600; run(20); t.speedup = 1; check(t.p.stage == GONE && t.p.cause == 2, "three hours with no energy is the end"); run(1); shot("30-gone"); run(5); shot("31-gone");
  t.tap(120, 205); run(.2); check(t.p.stage == CHOOSE, "starting again");
  // How long does a pet nobody touches last?
  t.tap(60, 120); t.speedup = 600; uint32_t from = clk; while (t.p.stage != GONE && clk - from < 300000) run(1); printf("untouched pet lived %.1f hours\n", t.p.age / H);
  return bugs != 0;
}
