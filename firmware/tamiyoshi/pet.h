// Tamiyoshi for a round 240x240 touch screen. Everything here is plain C++ with no hardware
// calls, so the same file runs on the board (tamiyoshi.ino) and on a computer (../sim/sim.cpp).
// The life rules and the drawings follow ../../app.js.
#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "dishes.h"
#include "font.h"

enum Col : uint8_t { BG, INK, MID };
enum Stage : uint8_t { CHOOSE, EGG, BABY, CHILD, ADULT, GONE };
enum Kind : uint8_t { CHICK, CAT, RABBIT };
enum Anim : uint8_t { NONE, HAPPY, NO, HATCH, SHAKE, EAT, CLEAN, TOILET, HEAL, BED, WAKE, GROW, LEAVE, ARRIVE, MEET };
enum Need : uint8_t { IDLE, SPENT, DYING, SICK, SAD, TOILET_NEED, HUNGRY, DIRTY, TIRED, BORED, OUTING };
enum Act : uint8_t { A_NONE, A_FEED, A_PLAY, A_CLEAN, A_SLEEP, A_TOILET, A_HEAL, A_WAKE, A_JUMP, A_MOON, A_HOME, A_BACK };
enum Screen : uint8_t { HOME, RING, PICK };

static const float H = 3600;
static const uint32_t SAVE_MAGIC = 0x54414D31; // changes whenever the layout of Pet does

struct Pet {
  uint32_t magic;
  uint8_t stage, kind, was, dish, poop, cause;
  bool sick, asleep, crown, moon, friendHere;
  float warmth, food, fun, energy, health, age, dirt, poopIn, holding, care, anger, stuffed;
  float awakeTired, spentFor, sleptFor, sadFor, placeFor, sinceOut;
  int32_t best[2];
};

struct Item { float x, w, h; bool passed, on; };
struct Game { bool on, moon, over, pal; int score; float y, vy, speed, gap, ground, palY, palV; uint32_t ended; Item items[8]; };
// How a body is drawn, apart from the pet's own state: also used for the friend.
struct Look { uint8_t kind, stage; bool run, air, asleep, sick, happy, crown, antennas; int temper; };

class Tamiyoshi {
public:
  uint8_t fb[240 * 240];
  Pet p;
  bool dark = false, dirtySave = false;
  float speedup = 1; // testing only
  uint32_t (*rnd32)() = nullptr;

  void begin(const Pet *saved, uint32_t ms) {
    now = last = ms;
    if (saved && saved->magic == SAVE_MAGIC && saved->stage <= GONE && saved->kind <= RABBIT && saved->dish < DISH_COUNT) p = *saved;
    else fresh();
  }
  Need need() const {
    return p.energy <= 0 ? SPENT : p.health < 25 ? DYING : p.sick || p.health < 45 ? SICK : p.fun <= 0 ? SAD
      : p.poopIn <= 0 && !p.moon ? TOILET_NEED : p.food < 25 ? HUNGRY : p.poop > 1 || p.dirt > 60 ? DIRTY
      : p.energy < 20 ? TIRED : p.fun < 25 ? BORED : p.sinceOut > 5 * H && !p.moon ? OUTING : IDLE;
  }
  bool alive() const { return p.stage >= BABY && p.stage <= ADULT; }
  bool calling() const { return alive() && !p.asleep && !game.on && need() != IDLE; }
  bool playing() const { return game.on; }
  Screen where() const { return screen; }
  Anim doing() const { return anim; }

  // One finger touching the glass, in screen pixels.
  void tap(int x, int y) {
    touched = now;
    if (game.on) { jump(); return; }
    if (p.stage == CHOOSE) { p.kind = x < 86 ? CHICK : x < 154 ? CAT : RABBIT; p.stage = EGG; dirtySave = true; return; }
    if (p.stage == EGG) { warm(8); return; }
    if (p.stage == GONE) { if (y > 180) { fresh(); dirtySave = true; } return; }
    if (screen != HOME) {
      Act list[6]; int n = options(list);
      for (int i = 0; i < n; i++) { int bx, by; spot(i, n, bx, by); if (hyp(x - bx, y - by) <= discR() + 5) { screen = HOME; press(list[i]); return; } }
      screen = HOME; return;
    }
    if (busy()) return;
    if (y > 178) { if (p.asleep) press(A_WAKE); else { screen = RING; msg = nullptr; } return; }
    poke();
  }
  // The whole device was shaken.
  void shaken() {
    touched = now;
    if (p.stage == EGG) { warm(12); return; }
    if (!alive() || game.on || busy() || now - lastShake < 1500) return;
    lastShake = now; screen = HOME;
    if (p.asleep) { flash("ששש... אני ישן."); return; }
    p.anger = clamp(p.anger + 8); play(NO, 900); flash(temper() ? "די לנענע אותי!" : "וואו, הכול מסתובב!");
  }

  void frame(uint32_t ms) {
    float dt = (ms - last) / 1000.f; last = ms; now = ms;
    for (float s = dt * speedup; s > 0; s -= 30) step(s < 30 ? s : 30);
    if (later && now >= laterAt) { flash(later); later = nullptr; }
    if (anim && now - animAt >= animFor) finish();
    if (game.on) run(dt < .04f ? dt : .04f);
    if (screen != HOME && now - touched > 12000) screen = HOME;
    if (msg && now >= msgUntil) msg = nullptr;
    draw();
  }

private:
  uint32_t now = 0, last = 0, touched = 0, lastShake = 0, msgUntil = 0, laterAt = 0, animAt = 0, animFor = 0;
  const char *msg = nullptr, *later = nullptr;
  char buf[160];
  Anim anim = NONE;
  bool bad = false, toMoon = false;
  int hadPoop = 0; float hadDirt = 0;
  Screen screen = HOME;
  Game game = {};

  static float clamp(float v) { return v < 0 ? 0 : v > 100 ? 100 : v; }
  static float hyp(float a, float b) { return sqrtf(a * a + b * b); }
  float rnd() { return (rnd32 ? rnd32() : 0) / 4294967296.f; }
  void flash(const char *t, uint32_t ms = 2500) { msg = t; msgUntil = now + ms; }
  void afterwards(const char *t, uint32_t ms) { later = t; laterAt = now + ms; }
  void play(Anim a, uint32_t ms) { anim = a; animAt = now; animFor = ms; later = nullptr; }
  bool busy() const { return anim && anim != HAPPY && anim != NO && anim != SHAKE && anim != GROW && anim != WAKE; }
  int temper() const { return p.anger >= 100 ? 2 : p.anger >= 33 ? 1 : 0; }
  bool grown() const { return p.stage != BABY; }

  void fresh() {
    memset(&p, 0, sizeof p); p.magic = SAVE_MAGIC; p.stage = CHOOSE;
    p.food = 55; p.fun = 50; p.energy = 85; p.health = 100; p.poopIn = .5f * H; p.care = 70;
    p.dish = (uint8_t)(rnd() * DISH_COUNT) % DISH_COUNT; anim = NONE; msg = later = nullptr; screen = HOME; game.on = false;
  }
  void warm(float n) { p.warmth += n; play(SHAKE, 500); flash("הביצה זזה קצת."); }

  // All needs are 0-100, in seconds. There is no clock on the board, so time stands still while it is off.
  float drop(float v, float hours, float dt) const {
    float d = dt * 100 / (hours * H);
    if (!p.asleep) return clamp(v - d);
    return fmaxf(fminf(v, 15), v - d * .35f);
  }
  void ill(const char *why) { if (p.sick) return; p.sick = true; p.health = fminf(p.health, 60); flash(why, 6000); }
  void step(float dt) {
    if (p.stage == GONE || p.stage == CHOOSE) return;
    if (p.stage == EGG) { p.warmth += dt * 100 / 60; if (p.warmth >= 100) { p.stage = BABY; play(HATCH, 1800); flash("היי! אני טמיושי!", 4000); dirtySave = true; } return; }
    p.age += dt;
    bool wish = !p.asleep && need() != IDLE;
    p.anger = clamp(p.anger + (wish ? dt * 100 / 1800 : -dt * 100 / 90));
    p.sleptFor = p.asleep ? p.sleptFor + dt : 0;
    p.food = drop(p.food, 9, dt);
    p.fun = p.moon ? clamp(p.fun + dt * 100 / 1200) : p.sleptFor > 48 * H ? clamp(p.fun - dt * 100 / (24 * H)) : drop(p.fun, wish ? 4 : 8, dt);
    p.sadFor = p.fun <= 0 ? p.sadFor + dt : 0;
    p.energy = clamp(p.energy + (p.asleep ? dt * 100 / 30 : -dt * 100 / ((p.moon ? 5 : 14) * H)));
    p.stuffed = fmaxf(0, p.stuffed - dt / (2 * H));
    p.awakeTired = p.asleep ? 0 : p.energy <= 0 ? p.awakeTired + dt : p.awakeTired;
    if (p.awakeTired >= 4 * H) ill("לא ישנתי מספיק ונהייתי חולה.");
    p.spentFor = !p.asleep && p.energy <= 0 ? p.spentFor + dt : 0;
    p.sinceOut = p.moon ? 0 : p.sinceOut + dt;
    if (p.moon && !game.on) { p.placeFor += dt; if (p.placeFor > 1800 || p.energy < 8) { p.moon = p.friendHere = false; flash("חזרנו הביתה.", 4000); } }
    if (!p.asleep && !p.moon) { p.poopIn -= dt; if (p.poopIn <= 0) p.holding += dt; p.dirt = clamp(p.dirt + dt * 10 / H); }
    if (p.holding >= H) { if (p.poop < 4) p.poop++; p.fun = clamp(p.fun - 35); emptied(); flash("אופס... לא הספקתי.", 6000); if (!anim) play(NO, 1200); }
    float harm = p.asleep ? 0 : (p.food <= 0) + (p.fun <= 0) * .5f + (p.poop >= 3) * .7f + (p.dirt >= 100) * .5f + (p.sick ? 1.3f : 0);
    p.health = clamp(p.health + (harm > 0 ? -dt * 100 / (72 * H) * fminf(1, harm) : dt * 100 / (36 * H)));
    p.care += ((p.food + p.fun + p.health) / 3 - p.care) * fminf(1, dt / (24 * H));
    if (p.health <= 0 || p.sadFor >= 48 * H || p.spentFor >= 3 * H) {
      p.cause = p.health <= 0 ? 0 : p.spentFor >= 3 * H ? 2 : 1; p.was = p.stage; p.stage = GONE;
      p.moon = p.friendHere = p.asleep = false; game.on = false; anim = NONE; msg = later = nullptr; screen = HOME; dirtySave = true; return;
    }
    uint8_t next = p.age >= 72 * H ? ADULT : p.age >= H ? CHILD : BABY;
    if (next != p.stage) { p.stage = next; if (next == ADULT) p.crown = p.care > 65; if (!busy()) play(GROW, 2000); flash("גדלתי!", 4000); dirtySave = true; }
  }
  void emptied() { p.holding = 0; p.poopIn = (3 + rnd() * 2) * H; }

  void poke() {
    if (p.asleep) { flash("ששש... אני ישן."); return; }
    static const char *say[] = {"היי! זה מדגדג.", "די לגעת בי!", "תפסיק כבר!!"};
    flash(say[temper()]); p.anger = clamp(p.anger + 12); play(temper() ? NO : HAPPY, temper() ? 600 : 1200);
  }
  void refuse(const char *why) { play(NO, 900); flash(why); }

  int options(Act *o) const {
    if (screen == PICK) { o[0] = A_JUMP; o[1] = A_MOON; return 2; }
    if (p.moon) { o[0] = A_PLAY; o[1] = A_FEED; o[2] = A_HOME; return 3; }
    o[0] = A_FEED; o[1] = A_PLAY; o[2] = A_CLEAN; o[3] = A_SLEEP; o[4] = A_TOILET; o[5] = A_HEAL; return 6;
  }
  int discR() const { return screen == PICK ? 42 : 27; }
  void spot(int i, int n, int &x, int &y) const {
    if (screen == PICK) { x = i ? 68 : 172; y = 118; return; }
    float a = i * 2 * (float)M_PI / n - (float)M_PI / 2; x = 120 + lroundf(cosf(a) * 89); y = 120 + lroundf(sinf(a) * 89);
  }
  static bool answers(Need n, Act a) {
    switch (n) {
      case HUNGRY: return a == A_FEED; case TIRED: case SPENT: return a == A_SLEEP; case DIRTY: return a == A_CLEAN;
      case TOILET_NEED: return a == A_TOILET; case SICK: case DYING: return a == A_HEAL;
      case BORED: case SAD: case OUTING: return a == A_PLAY || a == A_JUMP || a == A_MOON; default: return false;
    }
  }
  void press(Act a) {
    Need wish = need(); int mad = temper(); dirtySave = true;
    if ((a == A_PLAY || a == A_JUMP || a == A_MOON) && p.sick) { refuse("כואב לי. קודם תרופה."); return; }
    if ((a == A_PLAY || a == A_JUMP || a == A_MOON) && p.energy < 8) { refuse("אין לי כוח. קודם לישון."); return; }
    switch (a) {
      case A_FEED: feed(); break;
      case A_PLAY: if (p.moon) start(true); else { screen = PICK; msg = nullptr; } break;
      case A_JUMP: start(false); break;
      case A_MOON: toMoon = true; p.energy = clamp(p.energy - 3); msg = nullptr; play(LEAVE, 1300); break;
      case A_HOME: toMoon = false; p.energy = clamp(p.energy - 3); msg = nullptr; play(LEAVE, 1300); break;
      case A_CLEAN: hadPoop = p.poop; hadDirt = p.dirt; p.poop = 0; p.dirt = 0; p.energy = clamp(p.energy - 5); play(CLEAN, 2400); flash("מטאטאים...", 1800); afterwards("נקי.", 1800); break;
      case A_SLEEP: p.asleep = true; play(BED, 4200); flash("לילה טוב...", 4200); break;
      case A_WAKE: p.asleep = false; if (p.energy < 30) p.awakeTired += 2 * H; msg = nullptr; play(WAKE, 1200); break;
      case A_TOILET:
        if (p.poopIn > 1.2f * H) { refuse("אני לא צריך עכשיו."); break; }
        emptied(); p.fun = clamp(p.fun + 5); play(TOILET, 4400); flash("רגע... אני באמצע.", 2600); afterwards("אחחח, הרבה יותר טוב.", 2600); break;
      case A_HEAL: {
        bool was = p.sick || p.health < 70; // medicine without a reason makes a healthy pet ill
        if (was) { p.sick = false; p.stuffed = p.awakeTired = 0; p.health = clamp(p.health + 35); } else ill("");
        bad = !was; play(HEAL, 3800); flash("איי! רק דקירה קטנה.", 2200); afterwards(was ? "כבר יותר טוב." : "לא הייתי חולה! עכשיו אני כן.", 2200); break;
      }
      default: break;
    }
    if (answers(wish, a)) { if (mad && !game.on && a != A_PLAY) flash(mad == 2 ? "סוף סוף! כמה אפשר לחכות?!" : "סוף סוף!", 2000); p.anger = fmaxf(0, p.anger - 50); }
  }
  void feed() {
    bool over = p.food > 85;
    p.food = clamp(p.food + 25); p.poopIn -= .4f * H; p.dirt = clamp(p.dirt + 3); play(EAT, 2600);
    if (!over) { p.energy = clamp(p.energy + 8); flash("טעים!"); return; }
    p.stuffed++; flash("אוף, אכלתי יותר מדי."); if (p.stuffed >= 3) ill("אכלתי יותר מדי וכואבת לי הבטן.");
  }
  void finish() {
    Anim a = anim; anim = NONE;
    if (a == LEAVE) { p.moon = toMoon; p.placeFor = 0; p.friendHere = p.moon && rnd() < .5f; play(ARRIVE, 1300); if (!p.moon) flash("חזרנו הביתה."); }
    else if (a == ARRIVE && p.friendHere) { p.fun = clamp(p.fun + 10); play(MEET, 2800); flash("פגשתי את שניר!", 5000); }
    dirtySave = true;
  }

  // The jumping games: rocks at home, craters on the moon.
  static constexpr int RX = 22, FLOOR = 58;
  void start(bool moon) {
    memset(&game, 0, sizeof game); game.on = true; game.moon = moon; game.pal = moon && p.friendHere;
    game.speed = moon ? 36 : 42; game.gap = 30; anim = NONE; screen = HOME;
    flash(moon ? "לקפוץ מעל המכתשים!" : "לקפוץ מעל המכשולים!", 3000);
  }
  void jump() {
    if (game.over) {
      if (now - game.ended < 500) return;
      if (p.energy < 8) { game.on = false; flash("אין לי כוח. קודם לישון."); } else start(game.moon);
      return;
    }
    if (game.y <= 0) { game.vy = game.moon ? 92 : 117; game.y = .01f; }
  }
  void run(float dt) {
    Game &g = game;
    if (g.over) { if (now - g.ended > 2600) { g.on = false; msg = nullptr; if (g.score > 2) play(HAPPY, 1600); } return; }
    float pull = g.moon ? 160 : 313, move = g.speed * dt; g.ground += move; g.gap -= move;
    if (g.y > 0) { g.y += g.vy * dt; g.vy -= pull * dt; if (g.y <= 0) g.y = g.vy = 0; }
    if (g.gap <= 0) {
      static const float shape[3][2] = {{5, 6}, {4, 9}, {8, 5}}; int s = (int)(rnd() * 3) % 3;
      for (Item &o : g.items) if (!o.on) { o = {112, g.moon ? 9 + floorf(rnd() * 9) : shape[s][0], g.moon ? 0 : shape[s][1], false, true}; break; }
      g.gap = g.speed * (g.moon ? 1.75f + rnd() * .8f : 1.05f + rnd() * .8f);
    }
    if (g.pal) { // the friend runs ahead and always jumps in time, so he shows when to jump
      if (g.palY > 0) { g.palY += g.palV * dt; g.palV -= pull * dt; if (g.palY <= 0) g.palY = g.palV = 0; }
      else for (Item &o : g.items) if (o.on && o.x > 48 && o.x - 48 < g.speed * .25f) { g.palV = 92; g.palY = .01f; }
    }
    float reach = grown() ? 6 : 4;
    for (Item &o : g.items) if (o.on) {
      o.x -= move;
      if (!o.passed && o.x + o.w < RX - (g.moon ? 0 : reach)) { o.passed = true; g.score++; g.speed = fminf(g.moon ? 62 : 85, g.speed + 1.6f); }
      if (g.moon ? g.y <= 0 && o.x + 2 < RX && o.x + o.w - 2 > RX : o.x < RX + reach && o.x + o.w > RX - reach && g.y < o.h - 1) { lose(); return; }
      if (o.x < -40) o.on = false;
    }
  }
  void lose() {
    Game &g = game; g.over = true; g.ended = now; int32_t &b = p.best[g.moon]; if (g.score > b) b = g.score;
    p.fun = clamp(p.fun + fminf(45, 12 + g.score * 4) + (g.pal ? 6 : 0)); p.energy = clamp(p.energy - 4);
    snprintf(buf, sizeof buf, "%s: %d. השיא: %d", g.moon ? "מכתשים" : "מכשולים", g.score, (int)b); flash(buf, 5000); dirtySave = true;
  }

  // ---- Drawing. px() works on the same small grid as the web page, enlarged on this screen.
  int k = 3, ox = 24, oy = 64, turnX = 0, turnY = 0; bool turned = false;
  void dot(int x, int y, int w, int h, uint8_t c) {
    if (x < 0) { w += x; x = 0; } if (y < 0) { h += y; y = 0; } if (x + w > 240) w = 240 - x; if (y + h > 240) h = 240 - y;
    if (w > 0) for (; h > 0; h--, y++) memset(fb + y * 240 + x, c, w);
  }
  void px(float fx, float fy, int w = 1, int h = 1, uint8_t c = INK) {
    int x = floorf(fx + .5f), y = floorf(fy + .5f);
    if (turned) { int nx = turnX - y - h, ny = turnY + x; x = nx; y = ny; int t = w; w = h; h = t; }
    dot(ox + x * k, oy + y * k, w * k, h * k, c);
  }
  void oval(int cx, int cy, int rx, int ry, uint8_t c) {
    for (int y = -ry; y <= ry; y++) { float q = y / (ry + .5f); int w = lroundf(rx * sqrtf(fmaxf(0, 1 - q * q))); px(cx - w, cy + y, w * 2 + 1, 1, c); }
  }
  void disc(int cx, int cy, int r, uint8_t c) { for (int y = -r; y <= r; y++) { int w = sqrtf(r * r - y * y + r * .5f); dot(cx - w, cy + y, w * 2 + 1, 1, c); } }
  void rowsAt(const char *const *rows, int n, float x, float y, uint8_t c = INK) {
    for (int j = 0; j < n; j++) for (int i = 0; rows[j][i]; i++) if (rows[j][i] == '#') px(floorf(x + .5f) + i, floorf(y + .5f) + j, 1, 1, c);
  }
  template <int N> void sprite(const char *const (&rows)[N], float x, float y, uint8_t c = INK) { rowsAt(rows, N, x, y, c); }
  void box(int x, int y, int w, int h) { px(x, y, w, h, MID); px(x + 1, y + 1, w - 2, h - 2, BG); }
  static float ease(float n) { n = n < 0 ? 0 : n > 1 ? 1 : n; return n * n * (3 - 2 * n); }
  void spark(float x, float y, bool big) { px(x, y); if (big) { px(x - 1, y); px(x + 1, y); px(x, y - 1); px(x, y + 1); } }
  void heart(float x, float y, uint8_t c = INK) { static const char *const s[] = {".#.#.", "#####", "#####", ".###.", "..#.."}; sprite(s, x, y, c); }
  void poo(float x, float y) { static const char *const s[] = {"...#...", "..##...", "..####.", ".##.##.", "#######"}; sprite(s, x, y); }

  // ---- Text, right to left, with numbers kept left to right.
  static const Glyph *glyph(uint16_t c) { for (const Glyph &g : FONT) if (g.code == c) return &g; return nullptr; }
  static int wide(const Glyph *g) { int n = 0; while (g->rows[n] && g->rows[n] != '/') n++; return n; }
  static int advance(uint16_t c) { if (c == ' ') return 4; const Glyph *g = glyph(c); return g ? wide(g) + 1 : 0; }
  static int decode(const char *s, uint16_t *out, int max) {
    int n = 0; const uint8_t *u = (const uint8_t *)s;
    while (*u && n < max) { if (*u < 128) out[n++] = *u++; else if ((*u & 0xE0) == 0xC0 && u[1]) { out[n++] = (*u & 31) << 6 | (u[1] & 63); u += 2; } else u++; }
    return n;
  }
  static int measure(const uint16_t *t, int n) { int w = 0; for (int i = 0; i < n; i++) w += advance(t[i]); return w; }
  void put(uint16_t c, int x, int y, int s, uint8_t col) {
    const Glyph *g = glyph(c); if (!g) return; int gx = 0, gy = g->top;
    for (const char *r = g->rows; *r; r++) { if (*r == '/') { gx = 0; gy++; } else { if (*r == '#') dot(x + gx * s, y + gy * s, s, s, col); gx++; } }
  }
  void line(const uint16_t *t, int n, int right, int y, int s, uint8_t col) {
    for (int i = 0; i < n;) {
      int j = i; while (j < n && t[j] >= '0' && t[j] <= '9') j++;
      if (j > i) { int w = measure(t + i, j - i) * s; right -= w; int x = right; for (; i < j; i++) { put(t[i], x, y, s, col); x += advance(t[i]) * s; } }
      else { right -= advance(t[i]) * s; put(t[i], right, y, s, col); i++; }
    }
  }
  void label(const char *s, int cx, int y, int scale, uint8_t col) { uint16_t t[80]; int n = decode(s, t, 80); line(t, n, cx + (measure(t, n) - 1) * scale / 2 + scale, y, scale, col); }
  // Room between the edges of the round glass for a line whose top is at y.
  static int room(int y, int s) { int far = fmaxf(fabsf(120.f - y - 2 * s), fabsf(120.f - y - 8 * s)); return far >= 116 ? 0 : 2 * (int)sqrtf(116 * 116 - far * far); }
  // The largest size, then the fewest lines, that fits above the scene.
  void say(const char *s, uint8_t col) {
    uint16_t t[100]; int n = decode(s, t, 100); if (!n) return;
    for (int size = 3; size >= 2; size--) for (int lines = 1; lines <= (size == 3 ? 2 : 3); lines++) {
      int lh = size * 9, top = (size == 3 ? (lines == 1 ? 32 : 13) : lines == 1 ? 40 : lines == 2 ? 28 : 12), from[3], len[3], i = 0, used = 0;
      while (i < n && used < lines) {
        int end = -1, w = 0, j = i, fit = room(top + used * lh, size);
        for (; j <= n; j++) { if (j == n || t[j] == ' ') { if ((w - 1) * size <= fit) end = j; else break; } if (j < n) w += advance(t[j]); }
        if (end < 0) { // nothing fits in a narrow top line: leave it empty only if a line remains
          break;
        }
        from[used] = i; len[used++] = end - i; i = end + 1;
      }
      if (i < n && !(size == 2 && lines == 3)) continue;
      for (int q = 0; q < used; q++) { int w = (measure(t + from[q], len[q]) - 1) * size; line(t + from[q], len[q], 120 + w / 2 + size, top + q * lh, size, col); }
      return;
    }
  }

  const char *words() {
    if (p.stage == GONE) {
      static const char *why[] = {"", " מעצב", " כי נגמרה לו האנרגיה"};
      if (now / 5000 % 2) snprintf(buf, sizeof buf, "חיינו יחד %d ימים ו-%d שעות.", (int)(p.age / 86400), (int)fmodf(p.age / H, 24));
      else snprintf(buf, sizeof buf, "טמיושי מת%s.", why[p.cause % 3]);
      return buf;
    }
    if (msg) return msg;
    if (p.stage == CHOOSE) return "איזו חיה לגדל?";
    if (p.stage == EGG) return "חימום עוזר לביצה לבקוע";
    if (p.asleep) return p.sadFor > 0 ? "ששש... חלום עצוב." : p.energy >= 100 ? "ישנתי מספיק. אפשר להעיר אותי." : "ששש, ישנים.";
    switch (need()) {
      case SPENT: return "אין לי אנרגיה! לישון עכשיו, או שאני אמות!";
      case DYING: return "אני מרגיש ממש רע. תעזור לי!";
      case SICK: return "כואב לי. אפשר תרופה?";
      case SAD: return "אני ממש עצוב... תשחק איתי?";
      case TOILET_NEED: return "אני צריך שירותים!";
      case HUNGRY: snprintf(buf, sizeof buf, "בא לי %s!", DISHES[p.dish].name); return buf;
      case DIRTY: return "אפשר לנקות פה?";
      case TIRED: return "בא לי לישון!";
      case BORED: return "בא לי לשחק!";
      case OUTING: return "בא לי לצאת לטייל!";
      default: return p.moon ? (p.friendHere ? "כיף פה עם שניר!" : "אני על הירח!") : "הכול טוב.";
    }
  }

  void body(int cx, int floor_, const Look &l, uint32_t t) {
    static const int size[3][2] = {{7, 6}, {9, 8}, {10, 11}};
    int st = l.stage < BABY ? 0 : l.stage > ADULT ? 2 : l.stage - BABY, rx = size[st][0], ry = size[st][1];
    float since = (now - animAt) / 1000.f; bool well = anim == HEAL && !bad && since > 2.5f;
    float hop = l.run ? 0 : anim == HAPPY || well || anim == WAKE || anim == LEAVE || anim == ARRIVE || anim == MEET ? fabsf(sinf(t / 110.f)) * 5 : l.asleep ? (t / 1400) % 2 : (t / 500) % 2;
    int cy = lroundf(floor_ - ry - 2 - hop), g = (t / 900) % 11, ex = (l.run || l.asleep || anim ? 0 : g == 4 ? 1 : g == 8 ? -1 : 0) * 3;
    if (l.kind == RABBIT) for (int s = -1; s <= 1; s += 2) { int h = st ? 5 : 3; oval(cx + s * (rx - 4), cy - ry - h + 3, 2, h, INK); oval(cx + s * (rx - 4), cy - ry - h + 3, 1, h - 1, BG); }
    if (l.kind == CAT) for (int i = 0; i < 5; i++) { px(cx - rx + 1, cy - ry - 3 + i, i + 1, 1); px(cx + rx - 1 - i, cy - ry - 3 + i, i + 1, 1); }
    if (l.antennas) for (int q = -1; q <= 1; q += 2) { px(cx + q * 3, cy - ry - 1, 1, 2); px(cx + q * 3 - (q < 0), cy - ry - 3, 2, 2); }
    else if (l.kind == CHICK) { px(cx, cy - ry - 3, 1, 3); px(cx - 2, cy - ry - 2, 1, 2); px(cx + 2, cy - ry - 2, 1, 2); }
    int leg = floor_ - cy - ry, stride = l.run ? (l.air ? 2 : (now / 90) % 2 + 1) : 0;
    px(cx - 5, cy + ry, 3, leg - (stride == 1 ? 2 : 0)); px(cx + 3, cy + ry, 3, leg - (stride == 2 ? 2 : 0));
    oval(cx, cy, rx, ry, INK); oval(cx, cy, rx - 1, ry - 1, BG);
    if (l.kind == CHICK) { px(cx - rx - 2, cy + 1, 3, 3); px(cx + rx, cy + 1, 3, 3); }
    if (l.kind == CAT) for (int y = 2; y <= 4; y += 2) { px(cx - rx - 1, cy + y, 3, 1); px(cx + rx - 1, cy + y, 3, 1); }
    if (l.crown) { static const char *const c[] = {"#.#.#", "#####"}; sprite(c, cx - 2, cy - ry - (l.kind == CHICK ? 5 : 2)); }
    int ey = cy - 2, my = cy + 3; bool blink = (now / 160) % 22 == 0;
    for (int s = -1; s <= 1; s += 2) {
      int x = cx + s * 4 + ex - (s < 0);
      if (l.asleep || blink) px(x, ey + 1, 2, 1); else if (l.sick) { px(x, ey); px(x + 1, ey + 1); px(x, ey + 2); } else px(x, ey, 2, 3);
      if (l.temper) { px(x + (s < 0 ? -1 : 1), ey - 3, 2, 1); px(x + (s < 0 ? 1 : -1), ey - 2, 2, 1); }
      if (l.temper == 2) for (int i = 0; i < 2; i++) { float f = fmodf(t / 700.f + i * .5f, 1); px(cx + s * lroundf(rx + 2 + f * 5), cy - ry + 3 - f * 7, f < .5f ? 2 : 3, f < .5f ? 2 : 3, MID); }
    }
    bool open = anim == EAT && (now / 200) % 2;
    if (l.kind == CHICK) { px(cx + ex - 2, my - 1, 5, 1); px(cx + ex - 1, my + open, 3, 1); if (!open) px(cx + ex, my + 1); }
    else if (open) px(cx + ex - 1, my - 1, 3, 3);
    else if (l.asleep) px(cx, my);
    else if (l.happy) { px(cx + ex - 2, my); px(cx + ex - 1, my + 1, 3, 1); px(cx + ex + 2, my); }
    else { px(cx + ex - 1, my, 3, 1); px(cx + ex - 2, my + 1); px(cx + ex + 2, my + 1); }
  }
  Look self() const {
    float s = (now - animAt) / 1000.f; bool sick = anim == HEAL ? (bad ? s > 1 : s < 2.2f) : p.sick || p.health < 45;
    return {p.kind, p.stage, false, false, p.asleep, sick, !sick && (need() == IDLE || anim == HAPPY || anim == HEAL), p.crown, false, 0};
  }
  void bubble(int x, int f, int b) { oval(x, f - b + 1, b + 1, b, MID); oval(x, f - b + 1, b, b - 1, BG); }
  static Look buddy() { return {CHICK, BABY, false, false, false, false, true, false, true, 0}; }

  void living(int f) {
    box(5, 5, 15, 11); for (int i = 0; i < 4; i++) px(8 + i, 13 - i, 9 - i * 2, 1, MID); px(15, 7, 2, 2, MID);
    box(27, 4, 9, 9); px(31, 6, 1, 3, MID); px(31, 8, 3, 1, MID); px(31, 14, 1, (now / 500) % 2 ? 4 : 3, MID); px(30, 17, 3, 2, MID);
    px(50, 13, 9, 1, MID); for (int i = 0; i < 5; i++) px(50 - (i > 2), 8 + i, 9 + (i > 2 ? 2 : 0), 1, MID); px(54, 14, 1, f - 14, MID); px(51, f - 1, 7, 1, MID);
    box(12, 22, 34, 11); px(28, 23, 1, 9, MID); box(9, 26, 6, 11); box(43, 26, 6, 11); box(14, 31, 30, 5); px(10, f - 1, 3, 1, MID); px(45, f - 1, 3, 1, MID);
    px(18, f + 2, 28, 1, MID); px(16, f + 4, 32, 1, MID);
  }
  void kitchen(int f) {
    box(3, 9, 13, 29); px(3, 19, 13, 1, MID); px(13, 13, 1, 4, MID); px(13, 22, 1, 5, MID); px(6, 12, 2, 2, MID);
    box(19, 5, 20, 9); px(29, 5, 1, 9, MID); px(27, 9, 1, 2, MID); px(31, 9, 1, 2, MID);
    px(18, 25, 44, 2, MID); box(19, 26, 22, 12); px(30, 27, 1, 10, MID); px(28, 30, 1, 3, MID); px(32, 30, 1, 3, MID);
    box(41, 26, 20, 12); box(44, 30, 14, 6); for (int i = 0; i < 4; i++) px(44 + i * 4, 28, 2, 1, MID);
    box(46, 19, 10, 6); px(44, 20, 2, 1, MID); px(56, 20, 2, 1, MID); px(46, 18, 10, 1, MID);
    for (int i = 0; i < 3; i++) { float u = fmodf(now / 900.f + i / 3.f, 1); px(48 + i * 3 + lroundf(sinf(u * 6)), 16 - u * 9, 1, 2, MID); }
    px(23, 20, 1, 5, MID); px(21, 20, 2, 1, MID); px(21, 21, 1, 1, MID);
  }
  void bath(int f) {
    int r = 0; for (int y = 20; y < f; y += 6, r++) { px(-8, y, 80, 1, MID); for (int x = r % 2 * 5 - 10; x < 74; x += 10) px(x, y, 1, f - y < 6 ? f - y : 6, MID); }
    box(8, 4, 13, 13); px(11, 7, 1, 4, MID); px(13, 6, 1, 3, MID);
  }
  void bedroom(bool night) {
    px(3, 3, 18, 14); px(4, 4, 16, 12, night ? INK : BG); oval(11, 10, 4, 4, night ? BG : MID); if (night) oval(13, 9, 3, 4, INK);
    static const int star[3][2] = {{6, 6}, {17, 6}, {17, 13}}; if (night) for (int i = 0; i < 3; i++) if ((int)(now / 700) % 3 != i) px(star[i][0], star[i][1], 1, 1, BG);
    px(10, 31, 45, 5); px(11, 32, 43, 3, BG); px(10, 36, 2, 2); px(53, 36, 2, 2); px(54, 22, 2, 16); px(45, 28, 9, 3); px(46, 28, 7, 2, BG);
    px(57, 31, 7, 7); px(58, 32, 5, 5, MID); px(60, 34); px(60, 27, 1, 4); px(57, 22, 7, 5); if (!night) { px(58, 23, 5, 3, BG); px(60, 18); px(55, 19); px(60, 16); }
  }
  void sleeper(float s, bool out) {
    static const int size[3][2] = {{7, 6}, {9, 8}, {10, 11}}; int st = p.stage - BABY, rx = size[st][0], ry = size[st][1], X = 35, Y = 31 - rx;
    Look l = self(); l.crown = false;
    if (s < 1.1f) { float f = ease(s / .6f), h = ease((s - .6f) / .4f); l.asleep = false; body(lroundf(22 + 13 * fmaxf(f * .4f, h)), lroundf(38 - 7 * h - sinf(h * (float)M_PI) * 8), l, now); return; }
    l.asleep = out || s > 2.6f; turned = true; turnX = X; turnY = Y; body(0, ry + 2, l, now); turned = false;
    float pull = ease((s - 2.4f) / 1.1f); int end = lroundf(12 + (X - 5 - 12) * pull);
    if (pull > 0) for (int x = 12; x <= end; x++) {
      float d = (x - X) / (float)(ry + 3); int top = d * d < 1 ? lroundf(fminf(28, Y - (rx + 1) * sqrtf(1 - d * d))) : 28;
      px(x, top); px(x, top + 1, 1, 34 - top, x % 6 < 2 ? MID : BG); if (x == end || x == 12) px(x, top, 1, 35 - top);
    }
  }
  void moonscape(int f) {
    static const int st[][2] = {{5, 6}, {14, 15}, {24, 4}, {38, 9}, {59, 20}, {8, 26}, {47, 3}, {60, 5}, {-4, 14}, {67, 12}, {30, -14}, {68, 26}, {-5, 24}};
    for (unsigned i = 0; i < sizeof st / sizeof *st; i++) px(st[i][0], st[i][1], 1, 1, (now / 500 + i) % 5 ? BG : MID);
    oval(50, 11, 5, 5, BG); px(47, 9, 4, 2, MID); px(50, 12, 4, 2, MID);
    px(-8, f - 1, 80, 30, BG); px(4, 41, 6, 1, MID); px(24, 42, 8, 1, MID); px(48, 41, 9, 1, MID);
  }
  void dirt(float level, float from = -9) {
    static const char *const dust[] = {".#.#.", "#.#.#", ".###.", "#.#.#"}, *const stain[] = {".##..", "####.", ".####", "..#.."}, *const crumb[] = {"#..#.", "..#.."};
    static const int at[9][3] = {{22, 36, 0}, {12, 34, 1}, {41, 36, 0}, {52, 14, 2}, {34, 34, 1}, {9, 19, 2}, {58, 34, 1}, {27, 8, 2}, {46, 34, 1}};
    for (int i = 0; i < 9 && i < (int)(level / 11); i++) if (at[i][0] >= from) { if (at[i][2] == 0) sprite(crumb, at[i][0], at[i][1]); else if (at[i][2] == 1) sprite(dust, at[i][0], at[i][1], MID); else sprite(stain, at[i][0], at[i][1], MID); }
  }
  void syringe(int tip, int y, float press_) {
    px(tip, y, 6, 1); px(tip + 6, y - 1, 1, 3); px(tip + 7, y - 3, 13, 7); px(tip + 8, y - 2, 11, 5, BG);
    int fill = lroundf(9 * (1 - press_)), back = tip + 20 + lroundf(8 * (1 - press_));
    px(tip + 8, y - 2, fill, 5, MID); px(tip + 8 + fill, y - 2, 2, 5); px(tip + 10 + fill, y, back - tip - 10 - fill, 1); px(back, y - 2, 1, 5);
  }
  void broom(int x, int f) { for (int i = 0; i < 18; i++) px(x - 6 + i / 3.f, f - 24 + i, 2, 1); px(x - 2, f - 6, 7, 2); for (int i = 0; i < 4; i++) px(x - 3 + i * 2, f - 4, 1, 4); px(x - 2, f - 4, 7, 2); }

  void icon(Act a, int cx, int cy, int s, uint8_t c) {
    static const char *const pics[][9] = {
      {"#########", "#.......#", ".#.##..#.", ".#.##.#..", "..#...#..", "..#.##...", "...###...", "....#....", "........."},  // pizza slice
      {"..#####..", ".#..#..#.", "#...#...#", "#..###..#", "###...###", "#..###..#", "#...#...#", ".#..#..#.", "..#####.."},  // ball
      {".......##", "......##.", ".....##..", "....##...", ".####....", "######...", "#.#.##...", "#.#.#....", "#.#.#...."},  // broom
      {"...###...", ".###.....", ".##......", "###......", "###......", "###.....#", ".###...##", ".#######.", "...###..."},  // moon
      {"##.......", "##.......", "##.......", "#########", "########.", ".######..", "..####...", "..####...", ".######.."},  // toilet
      {"...###...", "...###...", "...###...", "#########", "#########", "#########", "...###...", "...###...", "...###..."},  // medicine
      {"....#....", ".#..#..#.", "...###...", "..#####..", "#.#####.#", "..#####..", "...###...", ".#..#..#.", "....#...."},  // sun
      {"...#.....", "...#.#...", ".#.#.#...", ".#.###...", ".###.....", "...#.....", "...#.....", "...#.....", "#########"},  // cactus
      {"....#....", "...###...", "...#.#...", "...###...", "..#####..", ".#.###.#.", ".#.###.#.", "....#....", "...#.#..."},  // rocket
      {"....#....", "...###...", "..#####..", ".#######.", "#########", ".#######.", ".##...##.", ".##...##.", ".##...##."},  // house
    };
    int i = a == A_BACK ? 9 : a - A_FEED;
    for (int y = 0; y < 9; y++) for (int x = 0; x < 9; x++) if (pics[i][y][x] == '#') dot(cx - 9 * s / 2 + x * s, cy - 9 * s / 2 + y * s, s, s, c);
  }
  void ring() {
    Act o[6]; int n = options(o); Need w = need();
    for (int i = 0; i < n; i++) {
      int x, y, r = discR(); spot(i, n, x, y); bool wanted = answers(w, o[i]) && (now / 400) % 2; // what it is asking for blinks
      disc(x, y, r, INK); if (!wanted) disc(x, y, r - 3, BG);
      icon(o[i], x, y - (screen == PICK ? 12 : 0), screen == PICK ? 4 : 3, wanted ? BG : INK);
      if (screen == PICK) label(o[i] == A_JUMP ? "לקפוץ" : "לירח", x, y + 7, 2, wanted ? BG : INK);
    }
    if (screen == PICK) { label("במה משחקים?", 120, 36, 3, INK); label("חזרה", 120, 184, 3, INK); return; }
    static const char *names[] = {"שובע", "שמחה", "אנרגיה", "בריאות"}; float v[] = {p.food, p.fun, p.energy, p.health};
    for (int i = 0; i < 4; i++) {
      int y = 82 + i * 18; uint16_t t[12]; int c = decode(names[i], t, 12); line(t, c, 170, y, 2, INK);
      dot(71, y + 4, 36, 12, INK); dot(73, y + 6, 32, 8, BG); int w2 = lroundf(v[i] * .32f); if (v[i] >= 25 || (now / 400) % 2) dot(105 - w2, y + 6, w2, 8, MID);
    }
  }

  void drawGame() {
    Game &g = game; int f = FLOOR; k = 2; ox = 24; oy = 58; uint8_t col = g.moon ? BG : INK;
    Look me = self(); me.run = true; me.air = g.y > 0 || g.over; me.sick = g.over; me.happy = true; me.stage = grown() ? CHILD : BABY; me.crown = false; me.asleep = false;
    if (!g.moon) {
      for (int c = 0; c < 2; c++) { float x = 108 - fmodf(g.ground * .2f + c * 65, 135); px(x + 2, 12, 8, 1, MID); px(x, 13, 13, 2, MID); }
      px(-12, f, 120, 1); for (int i = 0; i < 11; i++) px(108 - fmodf(g.ground + i * 12, 132), f + 3 + i % 2 * 2, 3, 1, MID);
      for (Item &o : g.items) if (o.on) {
        if (o.h == 9) { px(o.x + 1, f - 9, 2, 9); px(o.x - 1, f - 6, 2, 1); px(o.x - 1, f - 8, 1, 2); px(o.x + 3, f - 5, 2, 1); px(o.x + 4, f - 7, 1, 2); }
        else { px(o.x + 1, f - o.h, o.w - 2, o.h); px(o.x, f - o.h + 2, o.w, o.h - 2); px(o.x + 2, f - o.h + 1, 1, 1, BG); }
      }
      body(RX, f - lroundf(g.y), me, now);
    } else {
      memset(fb, INK, sizeof fb);
      for (int i = 0; i < 18; i++) px(108 - fmodf(g.ground * .12f + i * 37, 120), i * 17 % 50 - 2, 1, 1, (now / 400 + i) % 6 ? BG : MID);
      oval(78, 12, 7, 7, BG); px(74, 8, 5, 3, MID); px(78, 13, 5, 3, MID); px(-12, f, 132, 40, BG);
      for (int i = 0; i < 9; i++) px(108 - fmodf(g.ground + i * 16, 136), f + 9 + i % 2 * 3, 4, 1, MID);
      for (Item &o : g.items) if (o.on) { px(o.x - 2, f - 1, 3, 1, BG); px(o.x + o.w - 1, f - 1, 3, 1, BG); px(o.x, f, o.w, 5, INK); px(o.x + 2, f + 5, o.w - 4, 2, INK); }
      if (g.pal) { int y = f - lroundf(g.palY); bubble(48, y, 9); Look b = buddy(); b.run = !g.over; b.air = g.palY > 0; body(48, y, b, now + 230); }
      int y = g.over ? f + 6 : f - lroundf(g.y); bubble(RX, y, grown() ? 12 : 9); body(RX, y, me, now);
    }
    if (msg) say(msg, col); else { char n[12]; snprintf(n, sizeof n, "%d", g.score); label(n, 120, 14, 4, col); }
  }

  void draw() {
    memset(fb, BG, sizeof fb); dark = false; turned = false;
    if (game.on) { drawGame(); return; }
    if (screen != HOME) { ring(); return; }
    k = 3; ox = 24; oy = 64; const int f = 38; float s = (now - animAt) / 1000.f; if (!anim) s = 0;
    bool living_ = alive(), bedded = p.asleep, moon = p.moon && living_; dark = living_ && bedded && !(anim == BED && s < 2);
    if (moon) { memset(fb, INK, sizeof fb); moonscape(f); }
    else {
      if (bedded && living_) bedroom(dark);
      else if (p.stage != CHOOSE && p.stage != GONE) { if (anim == TOILET) bath(f); else if (living_ && (anim == EAT || ((!anim || anim == NO) && need() == HUNGRY))) kitchen(f); else living(f); }
      px(-8, f, 80, 1, MID); for (int x = -6; x < 72; x += 9) px(x, f + 3, 3, 1, MID);
    }
    say(words(), moon ? BG : INK);
    if (p.stage == CHOOSE) { for (int i = 0; i < 3; i++) body(9 + i * 23, f, {(uint8_t)i, BABY, false, false, false, false, true, false, false, 0}, now + i * 170); return; }
    if (p.stage == EGG) {
      int w = anim == SHAKE ? lroundf(sinf(now / 40.f) * 2) : (now / 1500) % 3 == 0 ? lroundf(sinf(now / 90.f)) : 0;
      oval(32 + w, 26, 9, 11, INK); oval(32 + w, 26, 8, 10, BG); px(28 + w, 20, 3, 2, MID); px(34 + w, 25, 4, 3, MID); px(27 + w, 29, 3, 2, MID);
      static const char *const crack[] = {"#...#...#", ".#.#.#.#.", "..#...#.."}; if (p.warmth > 50) sprite(crack, 28 + w, 23);
      if (anim == SHAKE) for (int x = 17; x < 50; x += 29) for (int i = 0; i < 5; i++) px(x + (now / 120 + i) % 2, 14 + i * 3, 1, 2, MID);
      return;
    }
    if (p.stage == GONE) {
      px(7, 27, 13, 11); px(8, 25, 11, 2); px(9, 24, 9, 1); px(8, 27, 11, 10, BG); px(9, 25, 9, 2, BG); heart(11, 28);
      static const char *const flower[] = {"##.##", "#...#", ".#.#.", "##.##"}; px(24, 35, 1, 3); px(25, 36); sprite(flower, 22, 31);
      int st = p.was <= BABY ? 6 : p.was == CHILD ? 8 : 11, y = (p.was == ADULT ? 37 : 34) + lroundf(sinf(now / 700.f) * 2);
      for (int i = 0; i < 4; i++) { px(44 - st - 6 + i, y - st - 6 + i, 4, 2, MID); px(44 + st + 3 - i, y - st - 6 + i, 4, 2, MID); }
      body(44, y, {p.kind, p.was, false, false, true, false, false, p.crown, false, 0}, now);
      int top = y - st * 2 - (p.kind == RABBIT ? 10 : 9); px(40, top, 9, 1); px(39, top + 1); px(49, top + 1); px(40, top + 2, 9, 1);
      label("להתחיל מחדש", 120, 198, 2, INK); return;
    }
    if (!moon) dirt(anim == CLEAN && s < 1.7f ? hadDirt : p.dirt, anim == CLEAN && s < 1.7f ? -4 + 76 * ease(s / 1.7f) : -9);
    Look me = self(); float x = bedded || anim ? 32 : 32 + lroundf(sinf(now / 2600.f) * 9); int ground = f;
    if (anim == HEAL) { x = 22; if (s > 1 && s < 1.5f) x += (now / 45) % 2 ? 1 : -1; } else if (me.sick && !bedded && (now / 1000) % 3 == 0) x += (now / 80) % 2;
    if (anim == NO && !bedded) x += lroundf(sinf(s * 22) * 3);
    if (anim == TOILET) {
      float on = ease((s - .3f) / .6f) - ease((s - 2.9f) / .6f); x = 14 + lroundf(28 * on); ground = f - lroundf(on >= .999f ? 8 : on > .05f ? 8 * on + 5 * sinf(on * (float)M_PI) : 0);
      if (s > 1.3f && s < 2.2f) x += (now / 60) % 2;
      px(53, 15, 8, 17); px(54, 16, 6, 15, BG); px(55, 18, 2, 1); px(52, 14, 10, 2);
    }
    if (anim == LEAVE) x = 32 + lroundf(56 * ease(s / 1.3f)); if (anim == ARRIVE) x = -24 + lroundf(56 * ease(s / 1.3f));
    if (p.friendHere && anim != ARRIVE && moon) {
      if (!anim || anim == HAPPY || anim == NO) x = 18 + lroundf(sinf(now / 1300.f) * 2); if (anim == MEET) x = 18; if (anim == EAT) x = 30;
      int mx = anim == MEET ? 78 - lroundf(31 * ease(s / 1.2f)) : anim == EAT ? 56 : 47;
      oval(mx, f - 9, 11, 10, MID); oval(mx, f - 9, 10, 9, BG); body(mx, f, buddy(), now + 230);
      if (anim == MEET && s > 1.2f) for (int i = 0; i < 2; i++) heart(31 + i * 3, 16 - fmodf(s * .6f + i * .5f, 1) * 14, BG);
    }
    if (moon) bubble(x, ground, p.stage == BABY ? 9 : p.stage == CHILD ? 12 : 15);
    me.temper = !me.sick && (!anim || anim == NO) ? temper() : 0;
    if (bedded) sleeper(anim == BED ? s : 9, anim != BED);
    else if (anim != GROW || (int)(s * 8) % 2 || s > 1.4f) body(x + (me.temper == 2 ? (now / 70) % 2 : 0), ground, me, now);
    if (anim == TOILET) {
      px(33, 30, 21, 2); px(35, 32, 17, 3); px(36, 32, 15, 2, BG); px(38, 35, 11, 3); px(39, 34, 9, 3, BG);
      if (s > 2.6f && s < 3.6f) for (int i = 0; i < 6; i++) { float a = s * 9 + i * 1.05f; px(43 + cosf(a) * 8, 27 + sinf(a) * 2 - (s - 2.6f) * 3, 2, 1, MID); }
      if (s > 3.4f) { spark(5, 18, (now / 130) % 2); spark(24, 14, (now / 130 + 1) % 2); spark(4, 28, (now / 130) % 2); }
    }
    static const int pile[] = {4, 55, 12, 47};
    if (!moon) for (int i = 0; i < p.poop; i++) poo(pile[i], f - 5);
    if (bedded && !(anim == BED && s < 3.4f)) { static const char *const z[] = {"####", "..#.", ".#..", "####"}; for (int i = 0; i <= (int)(now / 600) % 3; i++) sprite(z, 44 + i * 6, 14 - i * 5); }
    if (anim == EAT) {
      const Dish &d = DISHES[p.dish]; int n = 0; while (d.art[n]) n++; float dr = fminf(1, s / .5f); int bites = s < .6f ? 0 : (s - .6f) / .2f;
      if (bites < n) rowsAt(d.art + bites, n - bites, 7, 2 + dr * dr * (f - 2 - n) + bites);
      if (s > .6f && bites < n) for (int i = 0; i < 4; i++) { float q = fmodf(s * 2.5f + i * .25f, 1); px(17 + (i - 1.5f) * 6 * q, 27 - 6 * q + 14 * q * q); }
    }
    if (anim == HEAL) {
      int hit = 22 + (p.stage == BABY ? 7 : p.stage == CHILD ? 9 : 10) - 1; static const char *const plus[] = {".#.", "###", ".#."}; static const int at[] = {8, 38, 46, 54};
      if (s < 2.4f) syringe(lroundf(s < 2 ? 72 - (72 - hit) * ease(s) : hit + (72 - hit) * ease((s - 2) / .4f)), f - 9, ease((s - 1.1f) / .8f));
      else if (!bad) for (int i = 0; i < 4; i++) { float q = (s - 2.4f) * .8f + i * .12f; if (q < 1.2f) sprite(plus, at[i], 30 - q * 26); }
    }
    if (anim == HAPPY) { static const int at[] = {8, 50, 43}; for (int i = 0; i < 3; i++) heart(at[i], 22 - fmodf(s * .7f + i * .33f, 1) * 20, moon ? BG : INK); }
    if (anim == CLEAN) {
      float bx = -4 + 76 * ease(s / 1.7f); for (int i = 0; i < hadPoop; i++) poo(fmaxf(pile[i], bx + 4 + i * 2), f - 5);
      if (s < 1.7f) { broom(lroundf(bx), f); for (int i = 0; i < 3; i++) px(bx - 6 - i * 4, f - 2 - (int)(now / 90 + i) % 3, 1, 1, MID); }
      else { static const int at[][2] = {{8, 30}, {16, 14}, {50, 12}, {56, 30}, {44, 34}}; for (int i = 0; i < 5; i++) spark(at[i][0], at[i][1], (now / 130 + i) % 2); }
    }
    if (anim == HATCH) {
      float q = fminf(1, s / 1.1f); static const char *const a[] = {".####", "#....", "#....", "#.#.#", ".#.#."}, *const b[] = {"####.", "....#", "....#", "#.#.#", ".#.#."};
      float y = 28 - sinf(q * (float)M_PI) * 18 + q * 6; sprite(a, 24 - q * 22, y); sprite(b, 36 + q * 22, y);
    }
    if (anim == GROW) for (int i = 0; i < 8; i++) { float a = i * (float)M_PI / 4 + s, d = 12 + s * 8; spark(32 + cosf(a) * d, 22 + sinf(a) * d * .7f, i % 2); }
    // The button that opens the ring of actions, or wakes the pet up.
    if (!busy()) {
      bool call = calling() && (now / 500) % 2; disc(120, 214, 21, INK); if (!call) disc(120, 214, 18, BG); uint8_t c = call ? BG : INK;
      if (bedded) icon(A_WAKE, 120, 214, 3, c); else for (int i = -1; i <= 1; i++) disc(120 + i * 10, 214, 3, c);
    }
  }
};
