// Tamalulli, the pocket Tamiyoshi, for a round 240x240 touch screen. Everything here is plain C++ with no hardware
// calls, so the same file runs on the board (tamiyoshi.ino) and on a computer (../sim/sim.cpp).
// The life rules and the drawings follow ../../app.js.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dishes.h"
#include "font.h"
#include "talk.h"

// The picture is made of these roles; the mood decides which colour each of them is.
enum Col : uint8_t { BG, INK, MID, TEXT, BODY, SHADE, BLUSH, PAL, HEARTS, BROWN, WHITE, GOLD, COLOURS };
enum Mood : uint8_t { CALM, LOVE, CROSS, FURIOUS, QUEASY, BLUE, HUNGER, SLEEPY, NIGHT, SPACE, WATER, MUDDY, SKY, GREY, WARMTH, GRASS, SEA, STREET, NEON, TOYS };
static const uint32_t MOODS[][4] = { // background, ink, middle tone, text
  {0xBFE6D4, 0x21343A, 0x86BDA8, 0x21343A}, {0xFFD3B5, 0x4A2430, 0xF3A384, 0x4A2430}, {0xF7AE86, 0x43201C, 0xD97F58, 0x43201C}, {0xE4543F, 0x35100F, 0xB23426, 0xFFF0DC},
  {0xCBDB8E, 0x2F3B20, 0x98AD5E, 0x2F3B20}, {0x9DB9E3, 0x1E2A48, 0x6E8EC2, 0x1E2A48}, {0xFFE08A, 0x45301A, 0xE2B04C, 0x45301A}, {0xCDBBEA, 0x33264F, 0x9F88CC, 0x33264F},
  {0x35437E, 0x0E1434, 0x52629E, 0xE9E6FF}, {0xDCD6F5, 0x1B1745, 0x8F85CB, 0xF2EFFF}, {0xAEE3F2, 0x17374A, 0x74BCD4, 0x17374A}, {0xDCCB9C, 0x3E2F1C, 0xB09A66, 0x3E2F1C},
  {0xB5E0FA, 0x1D3350, 0x82BADF, 0x1D3350}, {0xC9CEDA, 0x2E3340, 0x9AA1B3, 0x2E3340}, {0xFFC27A, 0x4A2A1A, 0xEE9A4E, 0x4A2A1A},
  {0xD3EFA4, 0x24401F, 0x93C964, 0x24401F}, {0xCDEFFA, 0x14384F, 0x69B7D8, 0x14384F}, {0xF3D9C4, 0x3A2A3E, 0xC4A6A8, 0x3A2A3E}, {0x3A2A78, 0x120A30, 0x6C4BC4, 0xF6EEFF}, {0xFFE3C0, 0x40283A, 0xE5B98A, 0x40283A},
};
static const uint32_t FUR[][2] = {{0xFFDC4E, 0xF59A2E}, {0xF79A4B, 0xD46A2C}, {0xFBD0E2, 0xE58BB4}}; // chick, cat, rabbit: body and shade

enum Stage : uint8_t { CHOOSE, EGG, BABY, CHILD, ADULT, GONE };
enum Kind : uint8_t { CHICK, CAT, RABBIT };
enum Anim : uint8_t { NONE, HAPPY, NO, HATCH, SHAKE, EAT, TOILET, HEAL, BED, WAKE, GROW, LEAVE, ARRIVE, MEET, AMBULANCE, CURE, TREAT, REFUSE };
enum Need : uint8_t { IDLE, SPENT, DYING, SICK, SAD, TOILET_NEED, HUNGRY, DIRTY, TIRED, BORED, OUTING, MESSY, HURT, LONELY };
enum Act : uint8_t { A_NONE, A_FEED, A_PLAY, A_CLEAN, A_SLEEP, A_TOILET, A_HEAL, A_WAKE, A_OUT, A_HOME, A_TIDY };
enum Screen : uint8_t { HOME, CARDS, MIRROR, COOKING, BATH, BEDSIDE, TIDYING, TRAITING, NAMING };
// The places, and the game that is played in each. Jumping and bricks are played at home.
enum Place : uint8_t { INDOORS, PARK, BEACH, MOON, SKATE, GARDEN, LASER, BRICKS, ROCKS = INDOORS };

static const float H = 3600;
static const uint32_t SAVE_MAGIC = 0x54414D31; // new fields go at the end of Pet, so older saves still load

// What a finger on the body feels like to the pet, and what the player is holding out to it.
enum Feel : uint8_t { NOTHING, PETTED, TICKLED, HUGGED, NOSE, EYE_LEFT, EYE_RIGHT, BELLY, DIZZY };
enum Hand : uint8_t { EMPTY, FOOD, NEEDLE, SPONGE };

struct Pet {
  uint32_t magic;
  uint8_t stage, kind, was, dish, poop, cause;
  bool sick, asleep, crown, moon, friendHere;
  float warmth, food, fun, energy, health, age, dirt, poopIn, holding, care, anger, stuffed;
  float awakeTired, spentFor, sleptFor, sadFor, placeFor, sinceOut;
  int32_t best[2];
  uint8_t place; int32_t bests[8]; uint16_t traits; bool dishAsked; uint8_t ward[2], wardN, cured, legoN; float bandage, wardFor, legoFor; bool secret, found; uint8_t tried; float sinceCuddle; char name[20]; // added later; moon, best and dishAsked above are only read from older saves
};
static const size_t OLD_SAVE = offsetof(Pet, place);

struct Item { float x, y, vx, vy, w, h, t; uint8_t kind; bool on, passed, passed2; };
struct Rider { float y, vy, trick; bool air, ramp; };
struct Burst { float x, y, t; };
struct Game {
  bool on, over, pal, left, willing; uint8_t type, piece, shape; int score, lives, lane, warn, laid, px, py; uint32_t ended, hopAt;
  float x, y, palX, speed, gap, ground, time, next, duck, safe, rayX, rayT; Rider me, palRide; Item ball, bot, items[10]; Burst pop; int8_t cells[4][2]; uint8_t board[14][8];
};
// How a body is drawn, apart from the pet's own state: also used for the friend.
struct Look { uint8_t kind, stage; bool run, air, asleep, sick, happy, crown; uint8_t hat; int temper; bool squat = false; };

class Tamiyoshi {
public:
  uint8_t fb[240 * 240];
  Pet p;
  uint8_t rgb[COLOURS][3]; // the colours of this frame
  bool english = true, dirtySave = false;
  int cutOff = 0; // sentences that did not fit; for the tests
  float speedup = 1; // testing only
  uint32_t (*rnd32)() = nullptr;

  void begin(const Pet *saved, uint32_t ms) {
    now = last = ms;
    if (saved && saved->magic == SAVE_MAGIC && saved->stage <= GONE && saved->kind <= RABBIT && saved->dish < DISH_COUNT) p = *saved;
    else fresh();
    p.name[sizeof p.name - 1] = 0;
    if (!p.secret && p.stage != CHOOSE) { p.dish = (p.dish + 1 + (int)(rnd() * (DISH_COUNT - 1)) % (DISH_COUNT - 1)) % DISH_COUNT; p.secret = true; p.found = false; p.tried = 0; dirtySave = true; } // a pet from before its favourite was a secret gets a new one
    if (p.moon) { p.moon = false; p.place = MOON; } if (p.place > LASER) p.place = INDOORS;
    if (p.best[0] || p.best[1]) { p.bests[ROCKS] = p.best[0]; p.bests[MOON] = p.best[1]; p.best[0] = p.best[1] = 0; }
  }
  Need need() const {
    return p.wardN ? HURT : p.energy <= 0 ? SPENT : p.health < 25 ? DYING : p.sick || p.health < 45 ? SICK : p.fun <= 0 ? SAD
      : p.poopIn <= 0 && !p.place ? TOILET_NEED : p.food < 25 ? HUNGRY : p.poop > 1 || p.dirt > 60 ? DIRTY
      : p.legoFor > 1800 && !p.place ? MESSY : p.energy < 20 ? TIRED : p.fun < 25 ? BORED : p.sinceCuddle > cuddleEvery() ? LONELY : p.sinceOut > 5 * H && !p.place ? OUTING : IDLE;
  }
  // It wants attention half an hour after the last cuddle; a loving pet sooner, a shy one later.
  float cuddleEvery() const { return has(T_LOVING) ? 1200 : has(T_SHY) ? 3000 : 1800; }
  bool alive() const { return p.stage >= BABY && p.stage <= ADULT; }
  bool calling() const { return alive() && !p.asleep && !game.on && screen == HOME && need() != IDLE; }
  bool playing() const { return game.on; }
  const Game &round() const { return game; }
  int card() const { return cardNow(); }
  int propCount() const { return propN; }
  void propAt(int i, int &x, int &y, int &kind, bool &used) const { x = props[i].x; y = props[i].y; kind = props[i].kind; used = props[i].used; }
  void woundAt(int &x, int &y) const { float a, b; wound(p.ward[0], a, b); x = a * 3; y = b * 3; }
  int traitNow() const { return traitAt; }
  Screen where() const { return screen; }
  Anim doing() const { return anim; }

  Feel feels() const { return feel; }
  bool roaming() const { return wide(); }
  bool talkingNow() const { return talking(); }

  // Called on every frame with the state of the finger, in screen pixels.
  void touch(bool down, int x, int y) {
    if (down && !held) { held = true; touched = pressAt = now; startX = fx = x; startY = fy = y; far = 0; turns = 0; ticklish = 0; lastDx = 0; onBody = swallow = false; edge = 0; if (game.on) gameTouch(0); else if (scene()) sceneTouch(0); else onBody = land(x, y); }
    else if (down) {
      float dx = x - fx, dy = y - fy, d = hyp(dx, dy); if (d < 2) return;
      touched = now; far = fmaxf(far, hyp(x - startX, y - startY)); fx = x; fy = y;
      if (game.on) { gameTouch(1); return; } if (swallow) return; if (scene()) { sceneTouch(1); return; }
      if (edge) { pull(x - startX, y - startY); return; }
      if (onBody && far > 14) stroke(dx, dy, d);
    } else if (held) {
      held = carrying = false; int from = edge; edge = 0; if (game.on) { gameTouch(2); return; } grip = quitting = false; if (swallow) { swallow = false; return; } if (scene()) { sceneTouch(2); return; } leafing = false;
      if (from && far <= 14) nudge(from);
      if (!onBody) return;
      if (p.stage == CHOOSE) { chooseBy(fx - startX); return; }
      if (far <= 14 && now - pressAt < 500 && alive()) prod(startX, startY);
    }
  }
  // Which way is down, from the motion sensor: -1 to 1 along the screen's x and y.
  void lean(float x, float y) { leanX = x; leanY = y; }
  // The whole device was shaken.
  void shaken() {
    touched = now;
    if (p.stage == EGG) { warm(12); return; }
    if (screen == TRAITING) { settleTraits(); return; }
    if (!alive() || game.on || busy() || p.wardN || now - lastShake < 1500) return;
    lastShake = now; screen = HOME; hand = EMPTY;
    if (p.asleep) { flash(L("ששש... אני ישן.", "Shh... I'm asleep.")); return; }
    p.anger = clamp(p.anger + 8); sense(DIZZY, 2200); flash(temper() ? L("די לנענע אותי!", "Stop shaking me!") : L("וואו, הכול מסתובב!", "Whoa, everything spins!"));
  }

  void frame(uint32_t ms) {
    float dt = (ms - last) / 1000.f; last = ms; now = ms;
    for (float s = dt * speedup; s > 0; s -= 30) step(s < 30 ? s : 30);
    if (later && now >= laterAt) { flash(later); later = nullptr; }
    if (anim && now - animAt >= animFor) finish();
    if (game.on) run(dt < .04f ? dt : .04f);
    sceneFrame(dt < .1f ? dt : .1f); chat();
    if (hand && now - touched > 15000) hand = EMPTY;
    if (feel && now >= feelUntil) feel = NOTHING;
    if (held && onBody && !hand && far <= 14 && now - pressAt > 800) hug(dt);
    if (hand && alive()) offer(dt);
    settle(dt < .1f ? dt : .1f);
    if (msg && now >= msgUntil) msg = nullptr;
    draw();
  }

private:
  uint32_t now = 0, last = 0, touched = 0, lastShake = 0, msgUntil = 0, laterAt = 0, animAt = 0, animFor = 0;
  const char *msg = nullptr, *later = nullptr;
  char buf[160];
  Anim anim = NONE;
  bool bad = false; uint8_t bound = INDOORS;
  uint8_t deck = 0;
  bool leafing = false, grip = false, flicked = false; int edge = 0; float cardPos = 0, cardTo = 0, cardBase = 0, gripX = 0, gripY = 0, rootX = 0, rootY = 0; uint32_t rootAt = 0;
  Screen screen = HOME;
  Game game = {};
  bool held = false, onBody = false, carrying = false; float fx = 120, fy = 120, startX = 0, startY = 0, far = 0, lastDx = 0, leanX = 0, leanY = 0;
  int turns = 0; float ticklish = 0, rubbed = 0, near_ = 0; uint32_t pressAt = 0, turnAt = 0, feelUntil = 0, wishAt = 0, roamAt = 0, biteAt = 0;
  Feel feel = NOTHING; Hand hand = EMPTY; float handX = 120, handY = 200; int bites = 0; Need wished = IDLE;
  float size = 20, midX = 40, midY = 40, gazeX = 0, gazeY = 0; // the big figure, moving smoothly, in cells of 3 pixels
  float tone[COLOURS][3] = {}; bool toned = false;
  const char *L(const char *he, const char *en) const { return english ? en : he; }

  static float clamp(float v) { return v < 0 ? 0 : v > 100 ? 100 : v; }
  static float hyp(float a, float b) { return sqrtf(a * a + b * b); }
  float rnd() { return (rnd32 ? rnd32() : 0) / 4294967296.f; }
  void flash(const char *t, uint32_t ms = 2500) { msg = t; msgUntil = now + ms; }
  void afterwards(const char *t, uint32_t ms) { later = t; laterAt = now + ms; }
  void play(Anim a, uint32_t ms) { anim = a; animAt = now; animFor = ms; later = nullptr; }
  bool busy() const { return anim && anim != HAPPY && anim != NO && anim != SHAKE && anim != GROW && anim != WAKE; }
  int temper() const { return p.anger >= 85 ? 2 : p.anger >= 33 ? 1 : 0; }
  bool grown() const { return p.stage != BABY; }

  void fresh() {
    memset(&p, 0, sizeof p); p.magic = SAVE_MAGIC; p.stage = CHOOSE;
    p.food = 55; p.fun = 50; p.energy = 85; p.health = 100; p.poopIn = .5f * H; p.care = 70;
    p.dish = (uint8_t)(rnd() * DISH_COUNT) % DISH_COUNT; p.secret = true; anim = NONE; msg = later = nullptr; screen = HOME; hand = EMPTY; game.on = false; propN = 0; rubbed = 0;
  }
  void warm(float n) { p.warmth += n; play(SHAKE, 500); flash(p.warmth > 60 ? L("משהו זז בפנים!", "Something moved inside!") : L("הביצה זזה קצת.", "The egg moved a little.")); }
  void sense(Feel f, uint32_t ms) { feel = f; feelUntil = now + ms; }

  // ---- Touch. land() handles buttons and returns true when the finger is on the pet itself.
  bool land(int x, int y) {
    if (p.stage == CHOOSE) return true;
    if (p.stage == EGG) { warm(4); return true; }
    if (p.stage == GONE) { rubbed = 0; return true; }
    if (busy()) return false;
    if (y > (p.asleep ? 180 : 206)) { edge = 2; return false; }
    if (hand) { carrying = true; return false; }
    if (y < 32 && abs(x - 120) < 60) { edge = 3; return false; }
    Act wish = wishAct(); if (wish && !talking() && !wide() && hyp(x - 192, y - 50) < 26) { press(wish); return false; }
    if (p.place && !wide() && hyp(x - TOY_X, y - TOY_Y) < 28) { press(A_PLAY); return false; }
    if (!p.asleep && (x < 28 || x > 212)) { edge = 1; return false; }
    roamAt = now; // a touch calls it back to the glass
    return true;
  }
  // The rims: the sides and the bottom lead to the rooms, the top shows how it is doing, and at night the sun is pulled up.
  void pull(float dx, float dy) {
    if (p.asleep) { sunUp = fmaxf(0, fminf(70, -dy)); if (edge == 2 && dy < -58) { edge = 0; sunUp = 0; press(A_WAKE); } return; }
    if (edge == 3) { if (dy > 36) { edge = 0; swallow = true; enter(MIRROR); } return; }
    if (edge == 1 ? fabsf(dx) > 40 : dy < -36) { edge = 0; swallow = true; openCards(p.place ? PLACES : ROOMS); }
  }
  void nudge(int from) { sunUp = 0; if (p.asleep) { flash(L("משוך את השמש למעלה", "Pull the sun up to wake me")); return; } if (hand) { hand = EMPTY; return; } if (from == 3) enter(MIRROR); else openCards(p.place ? PLACES : ROOMS); }
  float sunUp = 0;
  void chooseBy(float swipe) {
    int by = swipe < -25 || (far <= 14 && startX > 180) ? 1 : swipe > 25 || (far <= 14 && startX < 60) ? 2 : 0;
    if (by) { p.kind = (p.kind + by) % 3; midX = by == 1 ? 70 : 10; return; }
    p.stage = EGG; size = 20; dirtySave = true;
  }
  void stroke(float dx, float dy, float d) {
    if (p.stage == EGG) { p.warmth += d * .04f; if (!anim) play(SHAKE, 300); return; }
    if (p.stage == GONE) { rubbed += d; if (rubbed > 260) { fresh(); dirtySave = true; onBody = false; } return; }
    if (!alive() || busy()) return;
    if (p.asleep) { sense(PETTED, 900); return; }
    cuddle(d / 900);
    // Quick rubbing from side to side is a tickle; anything calmer is petting.
    if (fabsf(dx) > 3 && fabsf(dx) > fabsf(dy)) { if (lastDx * dx < 0) { turns = now - turnAt < 450 ? turns + 1 : 1; turnAt = now; } lastDx = dx; }
    if (now - turnAt > 600) turns = 0;
    // Rubbing wipes off the dirt, and sweeps away what lies at its feet.
    if (p.dirt > 0) { float was = p.dirt; p.dirt = fmaxf(0, p.dirt - d * .05f); if (was >= 22 && p.dirt < 22) { flash(L("איזה כיף, אני נקי!", "Yay, I'm clean!")); play(HAPPY, 1400); dirtySave = true; react(CLEANED); } }
    if (p.poop && fy > 165 && fabsf(fx - 120) > 35) { rubbed += d; if (rubbed > 60) { rubbed = 0; p.poop--; dirtySave = true; if (!p.poop) flash(L("תודה, הרבה יותר טוב.", "Thanks, much better.")); } }
    if (turns >= 3) {
      if (feel != TICKLED) flash(temper() == 2 ? L("תפסיק כבר!!", "Stop it already!!") : L("חחח! זה מדגדג!", "Haha! That tickles!"));
      sense(TICKLED, 700); ticklish += d; if (p.fun < 60) p.fun = clamp(p.fun + d * .006f); p.energy = clamp(p.energy - d * .0008f);
      if (ticklish > 3500) { ticklish = 0; p.anger = clamp(p.anger + 40); flash(L("די! אני לא מצליח לנשום!", "Stop! I can't breathe!")); feel = NOTHING; play(NO, 900); }
    } else if (feel != TICKLED) {
      if (feel != PETTED && now - feelUntil > 6000) flash(p.sick ? L("זה קצת עוזר...", "That helps a bit...") : p.fun < 25 ? L("אל תפסיק...", "Don't stop...") : p.energy < 30 ? L("ממממ... אני עייף.", "Mmm... I'm sleepy.") : L("ממממ... נעים.", "Mmm... so nice."));
      sense(PETTED, 900); p.anger = fmaxf(0, p.anger - d * .06f); if (p.fun < 45) p.fun = clamp(p.fun + d * .008f); // company helps, but it is no game
    }
  }
  // Enough stroking, or three seconds in a hug, and it has had its share for a while.
  float cuddled = 0;
  void cuddle(float much) {
    if (now - lastCuddle > 5000) cuddled = 0; lastCuddle = now; cuddled += much; if (cuddled < 1) return; cuddled = 0;
    bool asked = need() == LONELY; p.sinceCuddle = 0; if (!asked) return;
    p.fun = clamp(p.fun + 12); p.anger = fmaxf(0, p.anger - 50); dirtySave = true; play(HAPPY, 2400);
    static const Line thanks[] = {{"זה בדיוק מה שהייתי צריך!", "Just what I needed!"}, {"אתה הכי טוב בעולם!", "You're the best!"}, {"עוד קצת? טוב, מספיק.", "A bit more? OK, that's enough."}};
    const Line &l = thanks[(int)(rnd() * 3) % 3]; flash(L(l.he, l.en), 3000);
  }
  uint32_t lastCuddle = 0;
  void hug(float dt) {
    if (p.stage == EGG) { p.warmth += dt * 6; if (!anim) play(SHAKE, 300); return; }
    if (!alive() || busy()) return;
    if (feel != HUGGED && !p.asleep) flash(p.energy < 60 ? L("אני נרדם לך ביד...", "Dozing off in your hand...") : L("חיבוק!", "A hug!"), 2500);
    sense(HUGGED, 400); if (p.asleep) return;
    cuddle(dt / 3);
    p.anger = fmaxf(0, p.anger - dt * 12); if (p.fun < 45) p.fun = clamp(p.fun + dt);
    if (p.energy < 60 && now - pressAt > 3500) { p.asleep = true; msg = nullptr; dirtySave = true; }
  }
  // A short touch: where it lands matters.
  void prod(int x, int y) {
    if (p.asleep) { flash(L("ששש... אני ישן.", "Shh... I'm asleep.")); return; }
    float dx = (x / 3.f - midX) / size, dy = (y / 3.f - midY) / size; int mad = temper();
    if (wide()) { dx = 1; dy = 0; }
    const char *cross[] = {"", L("די לגעת בי!", "Stop touching me!"), L("תפסיק כבר!!", "Stop it already!!")};
    if (fabsf(fabsf(dx) - .4f) < .2f && fabsf(dy + .12f) < .24f) { sense(dx < 0 ? EYE_LEFT : EYE_RIGHT, 1500); p.anger = clamp(p.anger + 15); flash(mad ? cross[mad] : L("איי! זו העין שלי!", "Ow! That's my eye!")); return; }
    if (mad) { p.anger = clamp(p.anger + 12); play(NO, 600); flash(cross[mad]); return; }
    if (fabsf(dx) < .24f && dy > -.05f && dy < .45f) { sense(NOSE, 1200); p.anger = clamp(p.anger + 4); flash(rnd() < .5f ? L("אפצ׳י!", "Achoo!") : L("היי, זה האף שלי!", "Hey, that's my nose!")); return; }
    p.anger = clamp(p.anger + 6);
    if (dy >= .45f) { sense(BELLY, 1200); flash(L("חחח, הבטן שלי!", "Haha, my belly!")); return; }
    if (dy < -.4f) { sense(PETTED, 900); flash(L("כן? אני כאן!", "Yes? I'm here!")); return; }
    play(HAPPY, 1200); flash(L("היי!", "Hi!"));
  }
  // Food and medicine are carried to the pet with a finger.
  void offer(float dt) {
    if (!carrying) { float q = fminf(1, dt * 6); handX += ((hand != NEEDLE ? 120 : 150) - handX) * q; handY += (190 - handY) * q; return; } // put down, it waits below
    handX = fx; handY = fy - (hand == FOOD ? 24 : 0);
    if (hand == SPONGE) { // foam wherever it is rubbed
      float d = hyp(fx - soapX, fy - soapY); soapX = fx; soapY = fy; if (d > 60 || hyp(fx / 3 - midX, fy / 3 - midY) > size * 1.25f) return; soaped += d; p.dirt = fmaxf(0, p.dirt - d * .12f);
      if (soaped > 1300) { soaped = 0; hand = EMPTY; p.dirt = 0; p.poop = 0; p.energy = clamp(p.energy - 5); p.anger = fmaxf(0, p.anger - 20); play(HAPPY, 2000); flash(L("איזה כיף, אני נקי!", "Yay, I'm clean!")); react(CLEANED); dirtySave = true; } return;
    }
    if (hand == FOOD) {
      if (hyp(handX - midX * 3, handY - (midY + size * .3f) * 3) < 34 && now - biteAt > 330) { if (mess >= 2) { hand = EMPTY; p.fun = clamp(p.fun - 3); p.anger = clamp(p.anger + 5); dirtySave = true; play(REFUSE, 1500); snprintf(buf, sizeof buf, L("איכס! %s", "Yuck! %s"), L(flaw.he, flaw.en)); flash(buf, 4000); return; }
        if (meal != APPLE && meal != p.dish) { hand = EMPTY; refuseMeal(); return; } biteAt = now; if (++bites >= 4) { hand = EMPTY; feed(); } }
    } else if (hyp(handX / 3 - midX, handY / 3 - midY) < size * .85f) { near_ += dt; if (near_ > .45f) { hand = EMPTY; heal(); } }
    else near_ = 0;
  }
  float soaped = 0, soapX = 0, soapY = 0;
  void refuseMeal() { // it won't touch it, and is as hungry as before
    if (!p.found) { // still a guessing game: no hard feelings
      bool again = p.tried >> meal & 1; p.tried |= 1 << meal; p.anger = clamp(p.anger + (again ? 10 : 3)); dirtySave = true; play(REFUSE, 1500);
      snprintf(buf, sizeof buf, again ? L("%s? כבר ניסינו את זה!", "%s? We tried that already!") : L("%s? לא. תנסה משהו אחר!", "%s? Nope. Try something else!"), menuName(meal)); flash(buf, 4500); return;
    }
    p.anger = clamp(p.anger + 15); p.fun = clamp(p.fun - 3); dirtySave = true; play(REFUSE, 1500); snprintf(buf, sizeof buf, L("%s? אני אוהב רק %s!", "%s? I only like %s!"), menuName(meal), L(DISHES[p.dish].name, DISHES[p.dish].en)); flash(buf, 4500);
  }
  bool talking() const { return msg || p.stage <= EGG || (calling() && !hand && (now - wishAt) % 20000 < 5000); }
  // The scenery is only for moments that need it, and now and then when nothing is going on.
  bool wide() const {
    if (anim == TOILET || anim == BED || anim == LEAVE || anim == ARRIVE || anim == MEET) return true;
    if (!alive() || p.asleep || hand || feel || held || p.wardN || need() != IDLE) return false;
    return p.place ? (now - roamAt) % 30000 > 21000 : now - roamAt > 60000 && (now - roamAt) % 75000 > 62000;
  }
  Act wishAct() const {
    if (!alive() || p.asleep) return A_NONE;
    switch (need()) {
      case HUNGRY: return A_FEED; case TIRED: case SPENT: return A_SLEEP; case TOILET_NEED: return A_TOILET; case SICK: case DYING: return A_HEAL;
      case DIRTY: return A_CLEAN; case BORED: case SAD: return A_PLAY; case OUTING: return A_OUT; case MESSY: return A_TIDY; default: return A_NONE;
    }
  }
  void settle(float dt) {
    if (need() != wished) { wished = need(); wishAt = now; }
    static const float full[] = {25, 28, 31}; float to = p.stage <= EGG ? 21 : full[p.stage == GONE ? 0 : p.stage - BABY], x = 40, y = 41;
    if (p.wardN || anim == TREAT) { to = 19; y = 43; } else if (screen == TRAITING) { to = 15; y = 43; } else if (screen == NAMING) { to = 13; y = 43; }
    else if (talking()) { to = p.stage <= EGG ? 19 : to * .78f; y = 53; }
    else if (alive() && !hand && !p.asleep && (now / 1000) % 30 >= 26) { to *= 1.35f; y = 44; } // comes right up to the glass
    if (feel == PETTED || feel == TICKLED) x += (fx - 120) * .02f;
    x += leanX * 2; y += leanY;
    float q = fminf(1, dt * 7); size += (to - size) * q; midX += (x - midX) * q; midY += (y - midY) * q;
    float lx = leanX * 2, ly = leanY; // the eyes follow the finger, or what it is holding
    if (held || hand) { float tx = hand ? handX : fx, ty = hand ? handY : fy; lx = (tx / 3 - midX) / 8; ly = (ty / 3 - midY) / 8; }
    else { int g = (now / 1300) % 9; if (g == 3) lx += 3; if (g == 6) lx -= 3; if (g == 7) ly -= 2; }
    lx = fmaxf(-4, fminf(4, lx)); ly = fmaxf(-3, fminf(3, ly)); q = fminf(1, dt * 12); gazeX += (lx - gazeX) * q; gazeY += (ly - gazeY) * q;
    colour(dt);
  }
  Mood mood() const {
    if (p.stage == GONE) return GREY;
    static const Mood there[] = {CALM, GRASS, SEA, SPACE, STREET, SKY, NEON, TOYS};
    if (game.on) return game.type == ROCKS ? SKY : there[game.type];
    if (anim == AMBULANCE) return SKY; if (p.wardN || anim == TREAT) return WATER;
    if (screen == CARDS) { int c = cardNow(); if (c >= MEAL) return HUNGER; static const Mood room[] = {HUNGER, TOYS, WATER, SLEEPY, QUEASY, GRASS, HUNGER}; if (c >= KITCHEN) return room[c - KITCHEN]; return deck == GAMES ? c == ROCKS ? SKY : TOYS : there[c]; }
    static const Mood in[] = {CALM, CALM, CALM, HUNGER, WATER, SLEEPY, TOYS, LOVE, LOVE}; if (screen == COOKING && meal == SALAD) return GRASS; if (screen != HOME && alive()) return in[screen];
    if (p.place == MOON && alive()) return SPACE;
    if (!alive()) return CALM;
    if (p.asleep) return anim == BED && now - animAt < 2000 ? SLEEPY : NIGHT;
    if (anim == HEAL && now - animAt < 1600) return QUEASY;
    if (feel == PETTED || feel == TICKLED || feel == HUGGED || feel == BELLY || anim == HAPPY || anim == HEAL || anim == GROW || anim == HATCH) return LOVE;
    if (hand == FOOD || anim == EAT) return HUNGER; if (hand == SPONGE) return WATER; if (anim == REFUSE) return CROSS;
    if (anim == TOILET) return WATER;
    if (temper()) return temper() == 2 ? FURIOUS : CROSS;
    switch (need()) {
      case SICK: case DYING: return QUEASY; case SAD: case BORED: case LONELY: return BLUE; case HUNGRY: return HUNGER; case TIRED: case SPENT: return SLEEPY;
      case TOILET_NEED: return WATER; case DIRTY: return MUDDY; case OUTING: return SKY; case MESSY: return TOYS; default: return there[p.place];
    }
  }
  static void mix(float *c, uint32_t with, float much) { for (int i = 0; i < 3; i++) c[i] += ((with >> (16 - i * 8) & 255) - c[i]) * much; }
  // Colours glide from one mood to the next.
  void colour(float dt) {
    static const uint32_t rest[] = {0xFF8C9E, 0x8FD0FF, 0xEF4668, 0x8A5C36, 0xFFFDF2, 0xFFC52E};
    Mood m = mood(); float to[COLOURS][3] = {};
    for (int i = 0; i < 4; i++) { mix(to[i], MOODS[m][i], 1); if (p.stage == EGG) mix(to[i], MOODS[WARMTH][i], fminf(1, p.warmth / 100)); }
    mix(to[BODY], FUR[p.kind][0], 1); mix(to[SHADE], FUR[p.kind][1], 1); for (int i = 0; i < 6; i++) mix(to[BLUSH + i], rest[i], 1);
    bool ill_ = m == QUEASY || (alive() && p.sick && m != NIGHT);
    for (int i = BODY; i <= BLUSH; i++) { if (ill_) mix(to[i], 0xB9D08A, .45f); if (m == FURIOUS) mix(to[i], 0xE23A24, .45f); if (m == CROSS) mix(to[i], 0xF06A40, .2f); if (m == BLUE) mix(to[i], 0x8FA9DA, .25f); if (m == GREY) mix(to[i], 0xFFFFFF, .5f); }
    if (m == NIGHT) for (int i = BODY; i < COLOURS; i++) mix(to[i], 0x35437E, .4f);
    float q = toned ? fminf(1, dt * 4) : 1; toned = true;
    for (int i = 0; i < COLOURS; i++) for (int j = 0; j < 3; j++) { tone[i][j] = tone[i][j] * (1 - q) + to[i][j] * q; rgb[i][j] = lroundf(tone[i][j]); }
  }

  // All needs are 0-100, in seconds. There is no clock on the board, so time stands still while it is off.
  float drop(float v, float hours, float dt) const {
    float d = dt * 100 / (hours * H);
    if (!p.asleep) return clamp(v - d);
    return fmaxf(fminf(v, 15), v - d * .35f);
  }
  void ill(const char *why) { if (p.sick) return; p.sick = true; p.health = fminf(p.health, 60); flash(why, 6000); }
  void step(float dt) {
    if (p.stage == GONE || p.stage == CHOOSE) return;
    if (p.stage == EGG) { p.warmth += dt * 100 / 60; if (p.warmth >= 100) { p.stage = BABY; play(HATCH, 1800); flash(L("היי! מי אני?", "Hi! Who am I?"), 4000); dirtySave = true; } return; }
    p.age += dt;
    bool wish = !p.asleep && need() != IDLE;
    p.anger = clamp(p.anger + (wish && !p.wardN ? dt * 100 / (has(T_SHORT) ? 600 : has(T_POLITE) ? 4500 : 1800) : -dt * 100 / 90));
    p.sleptFor = p.asleep ? p.sleptFor + dt : 0;
    p.food = drop(p.food, has(T_GREEDY) ? 7 : 9, dt);
    p.fun = p.place ? clamp(p.fun + dt * 100 / 1200) : p.sleptFor > 48 * H ? clamp(p.fun - dt * 100 / (24 * H)) : drop(p.fun, wish ? 4 : 8, dt);
    p.sadFor = p.fun <= 0 ? p.sadFor + dt : 0;
    p.energy = clamp(p.energy + (p.asleep ? dt * 100 / 30 : -dt * 100 / ((p.place ? 5 : 14) * (has(T_LAZY) ? 1.4f : has(T_HYPER) ? .75f : 1) * H)));
    p.stuffed = fmaxf(0, p.stuffed - dt / (2 * H));
    p.awakeTired = p.asleep ? 0 : p.energy <= 0 ? p.awakeTired + dt : p.awakeTired;
    if (p.awakeTired >= 4 * H) ill(L("לא ישנתי מספיק ונהייתי חולה.", "I'm ill from too little sleep."));
    p.spentFor = !p.asleep && p.energy <= 0 ? p.spentFor + dt : 0;
    p.bandage = fmaxf(0, p.bandage - dt); if (p.wardN && (p.wardFor += dt) > 1800) discharge(); // left alone, it is sent home after half an hour
    if (!p.asleep && !p.place) p.legoFor = p.legoN ? p.legoFor + dt : 0;
    if (!p.asleep && !game.on && !p.wardN) p.sinceCuddle += dt;
    p.sinceOut = p.place ? 0 : p.sinceOut + dt;
    if (p.place && !game.on) { p.placeFor += dt; if (p.placeFor > 1800 || p.energy < 8) { p.place = INDOORS; p.friendHere = false; if (screen == CARDS) screen = HOME; flash(L("חזרנו הביתה.", "We're back home."), 4000); } }
    if (!p.asleep && !p.place) { p.poopIn -= dt; if (p.poopIn <= 0) p.holding += dt; p.dirt = clamp(p.dirt + dt * 10 / H); }
    if (p.holding >= H) { if (p.poop < 4) p.poop++; p.fun = clamp(p.fun - 35); emptied(); flash(L("אופס... לא הספקתי.", "Oops... too late."), 6000); if (!anim) play(NO, 1200); }
    float harm = p.asleep ? 0 : (p.food <= 0) + (p.fun <= 0) * .5f + (p.poop >= 3) * .7f + (p.dirt >= 100) * .5f + (p.sick ? 1.3f : 0);
    p.health = clamp(p.health + (harm > 0 ? -dt * 100 / (72 * H) * fminf(1, harm) : dt * 100 / (36 * H)));
    p.care += ((p.food + p.fun + p.health) / 3 - p.care) * fminf(1, dt / (24 * H));
    if (p.health <= 0 || p.sadFor >= 48 * H || p.spentFor >= 3 * H) {
      p.cause = p.health <= 0 ? 0 : p.spentFor >= 3 * H ? 2 : 1; p.was = p.stage; p.stage = GONE;
      p.place = INDOORS; p.friendHere = p.asleep = false; p.wardN = 0; hand = EMPTY; game.on = false; anim = NONE; msg = later = nullptr; screen = HOME; dirtySave = true; return;
    }
    uint8_t next = p.age >= 72 * H ? ADULT : p.age >= H ? CHILD : BABY;
    if (next != p.stage) { p.stage = next; if (next == ADULT) p.crown = p.care > 65; if (!busy()) play(GROW, 2000); flash(L("גדלתי!", "I grew up!"), 4000); dirtySave = true; }
  }
  void emptied() { p.holding = 0; p.poopIn = (3 + rnd() * 2) * H; }

  void refuse(const char *why) { play(NO, 900); flash(why); }

  static bool answers(Need n, Act a) {
    switch (n) {
      case HUNGRY: return a == A_FEED; case TIRED: case SPENT: return a == A_SLEEP; case DIRTY: return a == A_CLEAN;
      case TOILET_NEED: return a == A_TOILET; case SICK: case DYING: return a == A_HEAL;
      case MESSY: return a == A_TIDY; case BORED: case SAD: case OUTING: return a == A_PLAY || a == A_OUT; default: return false;
    }
  }
  void press(Act a) {
    Need wish = need(); int mad = temper(); dirtySave = true;
    if ((a == A_PLAY || a == A_OUT) && p.sick) { refuse(L("כואב לי. קודם תרופה.", "I feel ill. Medicine first.")); return; }
    if ((a == A_PLAY || a == A_OUT) && p.energy < 8) { refuse(L("אין לי כוח. קודם לישון.", "I'm worn out. Sleep first.")); return; }
    switch (a) {
      case A_FEED: if (!p.place) { openCards(MEALS); break; } meal = APPLE; mess = 1; hand = FOOD; bites = 0; handX = 120; handY = 196; flash(L("תביא לי את זה לפה!", "Bring it to my mouth!"), 2500); break;
      case A_PLAY: if (p.place) start(p.place); else openCards(GAMES); break;
      case A_OUT: openCards(PLACES); break;
      case A_TIDY: if (p.legoN) startTidying(); else refuse(L("אין מה לסדר.", "Nothing to tidy.")); break;
      case A_HOME: travel(INDOORS); break;
      case A_CLEAN: takeSponge(); break;
      case A_SLEEP: startBedside(); break;
      case A_WAKE: p.asleep = false; if (p.energy < 30) p.awakeTired += 2 * H; msg = nullptr; play(WAKE, 1200); break;
      case A_TOILET: startBath(); break;
      case A_HEAL: hand = NEEDLE; near_ = 0; handX = 150; handY = 196; flash(L("תקרב אליי את התרופה.", "Bring me the medicine."), 2500); break;
      default: break;
    }
    if (answers(wish, a)) { if (mad && screen == HOME && !game.on) flash(mad == 2 ? L("סוף סוף! כמה אפשר לחכות?!", "Finally! What took you so long?!") : L("סוף סוף!", "Finally!"), 2000); p.anger = fmaxf(0, p.anger - 50); }
    else if (wish != IDLE && wish != HURT && wish != SPENT && wish != DYING && wish != LONELY && a != A_WAKE && a != A_HOME && !(p.place && a == A_FEED)) p.anger = clamp(p.anger + 10); // not what it asked for
  }
  void heal() {
    bool was = p.sick || p.health < 70; // medicine without a reason makes a healthy pet ill
    if (was) { p.sick = false; p.stuffed = p.awakeTired = 0; p.health = clamp(p.health + 35); } else ill("");
    bad = !was; play(HEAL, 3400); flash(L("איי! רק דקירה קטנה.", "Ow! Just a little prick."), 1800); afterwards(was ? L("כבר יותר טוב.", "I feel better.") : L("לא הייתי חולה! עכשיו אני כן.", "I wasn't ill! Now I am."), 1800); dirtySave = true; react(was ? HEALED : BAD);
  }
  void feed() {
    bool over = p.food > 85;
    p.food = clamp(p.food + 25); p.poopIn -= .4f * H; p.dirt = clamp(p.dirt + 3); play(EAT, 1500); dirtySave = true;
    if (meal == p.dish && !p.found) { // found it
      p.found = true; p.fun = clamp(p.fun + 20); p.anger = 0; p.energy = clamp(p.energy + 8); play(HAPPY, 3500); snprintf(buf, sizeof buf, L("%s! זה המאכל שאני הכי אוהב!", "%s! That's my favourite!"), menuName(meal)); flash(buf, 4500); return;
    }
    if (!over) { p.energy = clamp(p.energy + 8); if (!mess) p.fun = clamp(p.fun + 5); flash(mess ? L("טעים!", "Yummy!") : L("מושלם! ממש טעים!", "Perfect! So yummy!")); react(FED); return; }
    p.stuffed++; flash(L("אוף, אכלתי יותר מדי.", "Oof, I ate too much.")); if (p.stuffed >= 3) ill(L("אכלתי יותר מדי וכואבת לי הבטן.", "I ate too much. My tummy hurts."));
  }
  void finish() {
    Anim a = anim; anim = NONE;
    if (a == LEAVE) { p.place = bound; p.placeFor = 0; roamAt = now; p.friendHere = p.place && rnd() < .5f; play(ARRIVE, 1300); if (!p.place) flash(L("חזרנו הביתה.", "We're back home.")); }
    else if (a == ARRIVE && p.friendHere) { p.fun = clamp(p.fun + 10); play(MEET, 2800); snprintf(buf, sizeof buf, L("פגשתי את %s!", "I met %s!"), friendName()); flash(buf, 2800); }
    else if ((a == ARRIVE || a == MEET) && p.place) { roamAt = now; flash(a == MEET ? invitation() : placeLine(), 2600); if (a == ARRIVE) afterwards(invitation(), 2600); }
    else if (a == AMBULANCE) { p.place = INDOORS; p.friendHere = false; p.wardN = ailing; propN = 0; screen = HOME; msg = nullptr; }
    else if (a == CURE) { p.cured |= 1 << heals; if (p.wardN > 1) { p.ward[0] = p.ward[1]; p.wardN = 1; msg = nullptr; } else { play(TREAT, 2800); flash(L("הרבה יותר טוב. תודה, דוקטור!", "Much better. Thank you, doctor!"), 2800); } }
    else if (a == TREAT) discharge();
    dirtySave = true;
  }

#include "games.h"
#include "rooms.h"
#include "kitchen.h"
#include "naming.h"

  // ---- Drawing. px() works on the same small grid as the web page, enlarged on this screen.
  int k = 3, ox = 24, oy = 64, turnX = 0, turnY = 0; bool turned = false; int clipL = 0, clipR = 240;
  void dot(int x, int y, int w, int h, uint8_t c) {
    if (x < clipL) { w += x - clipL; x = clipL; } if (y < 0) { h += y; y = 0; } if (x + w > clipR) w = clipR - x; if (y + h > 240) h = 240 - y;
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
  void poo(float x, float y) { static const char *const s[] = {"...#...", "..##...", "..####.", ".##.##.", "#######"}; sprite(s, x, y, BROWN); }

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
    if (english) { int x = right - measure(t, n) * s; for (int i = 0; i < n; i++) { put(t[i], x, y, s, col); x += advance(t[i]) * s; } return; }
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
    for (int size = 3; size >= 2; size--) for (int lines = 1; lines <= (size == 3 ? 2 : 4); lines++) {
      int lh = size * 9, top = (size == 3 ? (lines == 1 ? 32 : 13) : lines == 1 ? 40 : lines == 2 ? 28 : lines == 3 ? 16 : 12), from[4], len[4], i = 0, used = 0;
      while (i < n && used < lines) {
        int end = -1, w = 0, j = i, fit = room(top + used * lh, size);
        for (; j <= n; j++) { if (j == n || t[j] == ' ') { if ((w - 1) * size <= fit) end = j; else break; } if (j < n) w += advance(t[j]); }
        if (end < 0) { // nothing fits in a narrow top line: leave it empty only if a line remains
          break;
        }
        from[used] = i; len[used++] = end - i; i = end + 1;
      }
      if (i < n && !(size == 2 && lines == 4)) continue;
      if (i < n) cutOff++;
      for (int q = 0; q < used; q++) { int w = (measure(t + from[q], len[q]) - 1) * size; line(t + from[q], len[q], 120 + w / 2 + size, top + q * lh, size, col); }
      return;
    }
  }

  const char *words() {
    if (p.stage == GONE) {
      const char *why[] = {"", L(" מעצב", " of sadness"), L(" כי נגמרה לו האנרגיה", " of exhaustion")};
      if (now / 5000 % 2) snprintf(buf, sizeof buf, L("חיינו יחד %d ימים ו-%d שעות.", "We had %d days and %d hours."), (int)(p.age / 86400), (int)fmodf(p.age / H, 24));
      else snprintf(buf, sizeof buf, L("%s מת%s.", "%s died%s."), called(), why[p.cause % 3]);
      return buf;
    }
    if (msg) return msg;
    if (p.stage == CHOOSE) return L("איזו חיה לגדל?", "Pick a pet");
    if (p.stage == EGG) return L("תלטף את הביצה כדי לחמם", "Rub the egg to warm it");
    if (p.asleep) return p.sadFor > 0 ? L("ששש... חלום עצוב.", "Shh... a sad dream.") : p.energy >= 100 ? L("ישנתי מספיק. אפשר להעיר אותי.", "I slept enough. Pull the sun up.") : L("ששש, ישנים.", "Shh, sleeping.");
    if (const char *g = grumble()) return g;
    switch (need()) {
      case MESSY: return L("אפשר לסדר את הלגו?", "Could you tidy the bricks?");
      case SPENT: return L("אין לי אנרגיה! לישון עכשיו, או שאני אמות!", "No energy! Let me sleep or I'll die!");
      case DYING: return L("אני מרגיש ממש רע. תעזור לי!", "I feel awful. Please help me!");
      case SICK: return L("כואב לי. אפשר תרופה?", "I feel ill. Medicine, please?");
      case SAD: return L("אני ממש עצוב... תשחק איתי?", "I'm so sad... Play with me?");
      case TOILET_NEED: return L("אני צריך שירותים!", "I need the toilet!");
      case HUNGRY: if (p.place) return L("אני רעב!", "I'm hungry!"); if (!p.found) return p.tried ? L("אני עדיין רעב! מה עוד יש?", "Still hungry! What else is there?") : L("אני רעב! נחש מה אני אוהב!", "I'm hungry! Guess what I love!"); snprintf(buf, sizeof buf, L("בא לי %s!", "I want %s!"), L(DISHES[p.dish].name, DISHES[p.dish].en)); return buf;
      case DIRTY: return p.poop > 1 ? L("אפשר לנקות פה?", "Could you wipe that up?") : L("אני מלוכלך! תשפשף אותי.", "I'm dirty! Rub me clean.");
      case TIRED: return L("בא לי לישון!", "I want to sleep!");
      case BORED: return L("בא לי לשחק!", "I want to play!");
      case LONELY: return (now - wishAt) / 20000 % 4 >= 2 ? L("אפשר חיבוק?", "Can I have a hug?") : L("תלטף אותי?", "Will you pet me?");
      case OUTING: return L("בא לי לצאת לטייל!", "I want to go out!");
      default: return p.place ? placeLine() : L("הכול טוב.", "All is well.");
    }
  }

  void body(int cx, int floor_, const Look &l, uint32_t t) {
    static const int size[3][2] = {{7, 6}, {9, 8}, {10, 11}}; const uint8_t fur = l.hat ? PAL : BODY;
    int st = l.stage < BABY ? 0 : l.stage > ADULT ? 2 : l.stage - BABY, rx = size[st][0], ry = size[st][1]; if (l.squat) { rx += 2; ry -= 3; }
    float since = (now - animAt) / 1000.f; bool well = anim == HEAL && !bad && since > 2.5f;
    float hop = l.run ? 0 : anim == HAPPY || well || anim == WAKE || anim == LEAVE || anim == ARRIVE || anim == MEET ? fabsf(sinf(t / 110.f)) * 5 : l.asleep ? (t / 1400) % 2 : (t / 500) % 2;
    int cy = lroundf(floor_ - ry - 2 - hop), g = (t / 900) % 11, ex = (l.run || l.asleep || anim ? 0 : g == 4 ? 1 : g == 8 ? -1 : 0) * 3;
    if (l.kind == RABBIT) for (int s = -1; s <= 1; s += 2) { int h = st ? 5 : 3; oval(cx + s * (rx - 4), cy - ry - h + 3, 2, h, INK); oval(cx + s * (rx - 4), cy - ry - h + 3, 1, h - 1, fur); }
    if (l.kind == CAT) for (int i = 0; i < 5; i++) { px(cx - rx + 1, cy - ry - 3 + i, i + 1, 1); px(cx + rx - 1 - i, cy - ry - 3 + i, i + 1, 1); }
    if (l.hat == SKATE || l.hat == GARDEN) { px(cx - 3, cy - ry - 3, 7, 1, HEARTS); px(cx - 4, cy - ry - 2, 9, 3, HEARTS); px(cx - 9, cy - ry, 5, 1); } // cap
    else if (l.hat == PARK) { px(cx - 3, cy - ry - 4, 7, 4, GOLD); px(cx - 8, cy - ry, 17, 1, BROWN); } // sun hat
    else if (l.hat == LASER) { px(cx - 5, cy - ry - 1, 11, 2); px(cx - 3, cy - ry - 3, 7, 2); px(cx, cy - ry - 6, 1, 3); px(cx - 1, cy - ry - 7, 3, 2, HEARTS); } // helmet with a sensor
    else if (l.hat == MOON) for (int q = -1; q <= 1; q += 2) { px(cx + q * 3, cy - ry - 1, 1, 2); px(cx + q * 3 - (q < 0), cy - ry - 3, 2, 2); }
    else if (!l.hat && l.kind == CHICK) { px(cx, cy - ry - 3, 1, 3); px(cx - 2, cy - ry - 2, 1, 2); px(cx + 2, cy - ry - 2, 1, 2); }
    int leg = floor_ - cy - ry, stride = l.run ? (l.air ? 2 : (now / 90) % 2 + 1) : 0;
    px(cx - 5, cy + ry, 3, leg - (stride == 1 ? 2 : 0)); px(cx + 3, cy + ry, 3, leg - (stride == 2 ? 2 : 0));
    oval(cx, cy, rx, ry, INK); oval(cx, cy, rx - 1, ry - 1, fur);
    if (l.kind == CHICK) { px(cx - rx - 2, cy + 1, 3, 3); px(cx + rx, cy + 1, 3, 3); }
    if (l.kind == CAT) for (int y = 2; y <= 4; y += 2) { px(cx - rx - 1, cy + y, 3, 1); px(cx + rx - 1, cy + y, 3, 1); }
    if (l.crown) { static const char *const c[] = {"#.#.#", "#####"}; sprite(c, cx - 2, cy - ry - (l.kind == CHICK ? 5 : 2)); }
    if (l.hat == PARK) px(cx - 8, cy - ry + 1, 17, 1, BROWN); if (l.hat == SKATE || l.hat == GARDEN) px(cx - 4, cy - ry, 9, 1, HEARTS);
    if (l.hat == BEACH) { px(cx - 6, cy - 3, 13, 5, WHITE); px(cx - 6, cy - 3, 13, 1); px(cx - 6, cy + 1, 13, 1); px(cx + 8, cy - ry - 3, 1, ry + 4, HEARTS); px(cx + 6, cy - ry - 3, 2, 1, HEARTS); } // mask and snorkel
    int ey = cy - 2, my = cy + 3; bool blink = (now / 160) % 22 == 0;
    for (int s = -1; s <= 1; s += 2) {
      int x = cx + s * 4 + ex - (s < 0);
      if (l.asleep || blink) px(x, ey + 1, 2, 1); else if (l.sick) { px(x, ey); px(x + 1, ey + 1); px(x, ey + 2); } else px(x, ey, 2, 3);
      if (l.temper) { px(x + (s < 0 ? -1 : 1), ey - 3, 2, 1); px(x + (s < 0 ? 1 : -1), ey - 2, 2, 1); }
      if (l.temper == 2) for (int i = 0; i < 2; i++) { float f = fmodf(t / 700.f + i * .5f, 1); px(cx + s * lroundf(rx + 2 + f * 5), cy - ry + 3 - f * 7, f < .5f ? 2 : 3, f < .5f ? 2 : 3, MID); }
    }
    bool open = false;
    if (l.kind == CHICK) { px(cx + ex - 2, my - 1, 5, 1); px(cx + ex - 1, my + open, 3, 1); if (!open) px(cx + ex, my + 1); }
    else if (open) px(cx + ex - 1, my - 1, 3, 3);
    else if (l.asleep) px(cx, my);
    else if (l.happy) { px(cx + ex - 2, my); px(cx + ex - 1, my + 1, 3, 1); px(cx + ex + 2, my); }
    else { px(cx + ex - 1, my, 3, 1); px(cx + ex - 2, my + 1); px(cx + ex + 2, my + 1); }
  }
  Look self() const {
    float s = (now - animAt) / 1000.f; bool sick = anim == HEAL ? (bad ? s > 1 : s < 2.2f) : p.sick || p.health < 45;
    return {p.kind, p.stage, false, false, p.asleep, sick, !sick && (need() == IDLE || anim == HAPPY || anim == HEAL), p.crown, 0, 0};
  }
  void bubble(int x, int f, int b) { oval(x, f - b + 1, b + 1, b, MID); oval(x, f - b + 1, b, b - 1, BG); }
  Look buddy() const { return {CHICK, BABY, false, false, false, false, true, false, p.place, 0}; }

  void living(int f) {
    box(5, 5, 15, 11); for (int i = 0; i < 4; i++) px(8 + i, 13 - i, 9 - i * 2, 1, MID); px(15, 7, 2, 2, MID);
    box(27, 4, 9, 9); px(31, 6, 1, 3, MID); px(31, 8, 3, 1, MID); px(31, 14, 1, (now / 500) % 2 ? 4 : 3, MID); px(30, 17, 3, 2, MID);
    px(50, 13, 9, 1, MID); for (int i = 0; i < 5; i++) px(50 - (i > 2), 8 + i, 9 + (i > 2 ? 2 : 0), 1, MID); px(54, 14, 1, f - 14, MID); px(51, f - 1, 7, 1, MID);
    box(12, 22, 34, 11); px(28, 23, 1, 9, MID); box(9, 26, 6, 11); box(43, 26, 6, 11); box(14, 31, 30, 5); px(10, f - 1, 3, 1, MID); px(45, f - 1, 3, 1, MID);
    px(18, f + 2, 28, 1, MID); px(16, f + 4, 32, 1, MID);
  }
  void bath(int f) {
    int r = 0; for (int y = 20; y < f; y += 6, r++) { px(-8, y, 80, 1, MID); for (int x = r % 2 * 5 - 10; x < 74; x += 10) px(x, y, 1, f - y < 6 ? f - y : 6, MID); }
    box(8, 4, 13, 13); px(11, 7, 1, 4, MID); px(13, 6, 1, 3, MID);
  }
  void bedroom(bool night) {
    px(3, 3, 18, 14); px(4, 4, 16, 12, night ? INK : WHITE); oval(11, 10, 4, 4, night ? TEXT : MID); if (night) oval(13, 9, 3, 4, INK);
    static const int star[3][2] = {{6, 6}, {17, 6}, {17, 13}}; if (night) for (int i = 0; i < 3; i++) if ((int)(now / 700) % 3 != i) px(star[i][0], star[i][1], 1, 1, TEXT);
    px(10, 31, 45, 5); px(11, 32, 43, 3, WHITE); px(10, 36, 2, 2); px(53, 36, 2, 2); px(54, 22, 2, 16); px(45, 28, 9, 3); px(46, 28, 7, 2, WHITE);
    px(57, 31, 7, 7); px(58, 32, 5, 5, MID); px(60, 34); px(60, 27, 1, 4); px(57, 22, 7, 5); if (!night) { px(58, 23, 5, 3, GOLD); px(60, 18); px(55, 19); px(60, 16); }
  }
  void sleeper(float s, bool out) {
    static const int size[3][2] = {{7, 6}, {9, 8}, {10, 11}}; int st = p.stage - BABY, rx = size[st][0], ry = size[st][1], X = 35, Y = 31 - rx;
    Look l = self(); l.crown = false;
    if (s < 1.1f) { float f = ease(s / .6f), h = ease((s - .6f) / .4f); l.asleep = false; body(lroundf(22 + 13 * fmaxf(f * .4f, h)), lroundf(38 - 7 * h - sinf(h * (float)M_PI) * 8), l, now); return; }
    l.asleep = out || s > 2.6f; turned = true; turnX = X; turnY = Y; body(0, ry + 2, l, now); turned = false;
    float pull = ease((s - 2.4f) / 1.1f); int end = lroundf(12 + (X - 5 - 12) * pull);
    if (pull > 0) for (int x = 12; x <= end; x++) {
      float d = (x - X) / (float)(ry + 3); int top = d * d < 1 ? lroundf(fminf(28, Y - (rx + 1) * sqrtf(1 - d * d))) : 28;
      px(x, top); px(x, top + 1, 1, 34 - top, x % 6 < 2 ? SHADE : PAL); if (x == end || x == 12) px(x, top, 1, 35 - top);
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
    for (int i = 0; i < 9 && i < (int)(level / 11); i++) if (at[i][0] >= from) { if (at[i][2] == 0) sprite(crumb, at[i][0], at[i][1], BROWN); else if (at[i][2] == 1) sprite(dust, at[i][0], at[i][1], MID); else sprite(stain, at[i][0], at[i][1], MID); }
  }
  void syringe(int tip, int y, float press_) {
    px(tip, y, 6, 1); px(tip + 6, y - 1, 1, 3); px(tip + 7, y - 3, 13, 7); px(tip + 8, y - 2, 11, 5, WHITE);
    int fill = lroundf(9 * (1 - press_)), back = tip + 20 + lroundf(8 * (1 - press_));
    px(tip + 8, y - 2, fill, 5, HEARTS); px(tip + 8 + fill, y - 2, 2, 5); px(tip + 10 + fill, y, back - tip - 10 - fill, 1); px(back, y - 2, 1, 5);
  }

  void icon(Act a, int cx, int cy, int s, uint8_t c) {
    static const char *const pics[][9] = {
      {"#########", "#.......#", ".#.##..#.", ".#.##.#..", "..#...#..", "..#.##...", "...###...", "....#....", "........."},  // pizza slice
      {"..#####..", ".#..#..#.", "#...#...#", "#..###..#", "###...###", "#..###..#", "#...#...#", ".#..#..#.", "..#####.."},  // ball
      {".......##", "......##.", ".....##..", "....##...", ".####....", "######...", "#.#.##...", "#.#.#....", "#.#.#...."},  // broom
      {"...###...", ".###.....", ".##......", "###......", "###......", "###.....#", ".###...##", ".#######.", "...###..."},  // moon
      {"##.......", "##.......", "##.......", "#########", "########.", ".######..", "..####...", "..####...", ".######.."},  // toilet
      {"...###...", "...###...", "...###...", "#########", "#########", "#########", "...###...", "...###...", "...###..."},  // medicine
      {"....#....", ".#..#..#.", "...###...", "..#####..", "#.#####.#", "..#####..", "...###...", ".#..#..#.", "....#...."},  // sun
      {"....##...", "....##...", "...###...", "..#.##.#.", ".#..###..", "...#.#...", "..#...#..", ".##...#..", "......##."},  // going out
      {"....#....", "...###...", "..#####..", ".#######.", "#########", ".#######.", ".##...##.", ".##...##.", ".##...##."},  // house
      {".........", ".##..##..", ".##..##..", "#########", "#########", "#########", "#########", "#########", "#########"},  // brick
    };
    int i = a - A_FEED;
    for (int y = 0; y < 9; y++) for (int x = 0; x < 9; x++) if (pics[i][y][x] == '#') dot(cx - 9 * s / 2 + x * s, cy - 9 * s / 2 + y * s, s, s, c);
  }
  // ---- The big pet: the round screen is its body.
  void bow(float x, float y, float w, float h, uint8_t c = INK) { // a curved line: a smile when h is positive, a frown when negative
    int n = lroundf(w); for (int i = -n; i <= n; i++) { float q = i / fmaxf(1, w); px(x + i, y + h * (1 - q * q), 1, 2, c); }
  }
  void bigBody(uint8_t kind, uint32_t t) {
    float R = size, s = (now - animAt) / 1000.f; bool sleep = p.asleep, ouch = anim == HEAL && s < 1.6f, sickly = !ouch && (p.sick || p.health < 45) && alive();
    bool soft = feel == PETTED || feel == HUGGED, joy = !sleep && (anim == HAPPY || anim == TREAT || feel == TICKLED || feel == BELLY || (anim == HEAL && !bad && !ouch));
    int mad = alive() && !joy && !soft && !sleep ? temper() : 0; Need w = alive() ? need() : IDLE; bool low = (w != IDLE || anim == REFUSE) && !joy && !soft && !sleep;
    float cx = midX, cy = midY, breath = sinf(t / (sleep ? 900.f : 520.f)) * .6f, rx = R + breath * .5f, ry = R * .9f + breath;
    if (joy) cy -= fabsf(sinf(t / 110.f)) * 2.5f;
    if (feel == TICKLED) cx += sinf(t / 35.f) * 1.3f;
    if (anim == NO || anim == REFUSE) cx += sinf(s * 22) * 3;
    if (feel == HUGGED) { ry -= 1.5f; rx += 1; }
    if (mad == 2) cx += (t / 70) % 2;
    if (w == TOILET_NEED && low) cx += sinf(t / 90.f) * 1.2f;
    if (feel == NOSE) cy += sinf(t / 40.f);
    if (feel == DIZZY) cx += sinf(t / 160.f) * 3;
    if (anim == GROW) { rx += sinf(t / 60.f); ry += cosf(t / 60.f); }
    int X = lroundf(cx), Y = lroundf(cy), A = lroundf(rx), B = lroundf(ry);
    // Ears, comb, wings and feet, behind the body.
    if (kind == CAT) for (int q = -1; q <= 1; q += 2) {
      int h = R * .55f, base = Y - B * .62f + (soft ? 2 : 0);
      for (int i = 0; i < h; i++) { int half = i * .55f; float mx = X + q * (R * .62f + (h - i) * .12f); px(mx - half - 1, base - h + i, half * 2 + 3, 1); if (i > 3) px(mx - half + 1, base - h + i, half * 2 - 1, 1, i > h * .4f ? BLUSH : BODY); }
    }
    if (kind == RABBIT) for (int q = -1; q <= 1; q += 2) {
      int h = R * .42f, ew = R * .19f, ex = X + q * lroundf(R * (soft ? .55f : .4f)), ey = Y - B - h + 5 + (soft || low ? 3 : 0) + (q > 0 && low ? 3 : 0);
      oval(ex, ey, ew, h, INK); oval(ex, ey, ew - 2, h - 2, BODY); oval(ex, ey, ew - 3, h - 4, SHADE);
    }
    if (kind == CHICK) {
      for (int q = -1; q <= 1; q++) { int h = q ? 3 : 5; oval(X + q * 4, Y - B - (q ? 0 : 2), 2, h, INK); oval(X + q * 4, Y - B - (q ? 0 : 2), 1, h - 1, SHADE); }
      float flap = joy ? sinf(t / 50.f) * 4 : 0;
      for (int q = -1; q <= 1; q += 2) { int wy = lroundf(Y + R * .2f - flap); oval(X + q * (A + 1), wy, R * .16f + 1, R * .3f, INK); oval(X + q * (A + 1), wy, R * .16f - 1, R * .3f - 2, SHADE); }
    }
    int tread = w == TOILET_NEED && low ? (t / 160) % 2 * 2 : 0;
    for (int q = -1; q <= 1; q += 2) { int ty = Y + B + 1 - (q > 0 ? tread : 0); oval(X + q * lroundf(R * .4f), ty, R * .22f, 3, INK); oval(X + q * lroundf(R * .4f), ty, R * .22f - 2, 1, SHADE); }
    oval(X, Y, A, B, INK); oval(X, Y, A - 2, B - 2, BODY);
    if (p.crown && alive()) { int y = Y - B - 3; px(X - 8, y, 17, 8); for (int i = -1; i <= 1; i++) px(X + i * 6 - 2, y - 3, 5, 4); px(X - 7, y + 3, 15, 4, GOLD); for (int i = -1; i <= 1; i++) px(X + i * 6 - 1, y - 2, 3, 6, GOLD); px(X - 1, y + 3, 3, 2, HEARTS); }
    // Dirt sits on the body until it is rubbed off.
    static const float smudge[6][2] = {{-.55f, .5f}, {.5f, -.55f}, {.6f, .45f}, {-.45f, -.6f}, {.05f, .72f}, {-.1f, -.72f}}; int n = alive() ? (int)((p.dirt - 10) / 12) : 0;
    for (int i = 0; i < n && i < 6; i++) { int sx = X + smudge[i][0] * R, sy = Y + smudge[i][1] * R * .9f; oval(sx, sy, 4, 2, BROWN); px(sx - 4, sy + 2, 3, 2, BROWN); px(sx + 2, sy - 4, 2, 2, BROWN); px(sx + 5, sy + 3, 1, 1, BROWN); }
    float ex = R * .4f, ey = Y - R * .12f + gazeY * .4f, gx = gazeX * .5f; int ew = fmaxf(2, R * .11f), eh = fmaxf(3, R * .17f);
    for (int q = -1; q <= 1; q += 2) oval(lroundf(X + q * R * .64f + gx), lroundf(Y + R * .2f), soft || joy ? 5 : 4, soft || joy ? 3 : 2, BLUSH);
    if (kind == CAT) for (int q = -1; q <= 1; q += 2) for (int i = 0; i < 2; i++) px(X + (q < 0 ? -A - 3 : A - 4), Y + R * .16f + i * 5, 8, 1);
    bool blink = (t / 140) % 28 == 0;
    for (int q = -1; q <= 1; q += 2) {
      int x = lroundf(X + q * ex + gx), y = lroundf(ey);
      if (feel == (q < 0 ? EYE_LEFT : EYE_RIGHT) || ouch) for (int i = -3; i <= 3; i++) px(x + (q < 0 ? 1 : -1) * (3 - abs(i)) - 1, y + i, 2, 1); // squeezed shut
      else if (sleep) bow(x, y, ew + 1, 2);
      else if (joy || soft) bow(x, y + 1, ew + 1, -3);
      else if (feel == DIZZY) { oval(x, y, eh, eh, INK); oval(x, y, eh - 1, eh - 1, WHITE); int a = (t / 90) % 4; px(x + (a == 0) * 2 - (a == 2) * 2 - 1, y + (a == 1) * 2 - (a == 3) * 2 - 1, 2, 2); }
      else if (blink) px(x - ew, y, ew * 2 + 1, 2);
      else if (sickly) for (int i = -3; i <= 3; i++) { px(x + i, y + i, 2, 1); px(x + i, y - i, 2, 1); }
      else {
        int gl = lroundf(gazeX * .5f); oval(x + gl, y, ew, eh, INK); px(x + gl - ew + 1, y - eh + 2, 2, 2, WHITE); px(x + gl + ew - 1, y + eh - 3, 1, 1, WHITE);
        if (w == TIRED || w == SPENT) { px(x - ew - 3, y - eh, ew * 2 + 7, eh, BODY); px(x - ew - 2, y, ew * 2 + 5, 1); } // heavy eyelids
      }
      if (mad) for (int i = 0; i < 7; i++) px(x + q * (i - 3), y - eh - 2 - i / 2, 1, 2);
      else if (low && (w == SAD || w == BORED || w == HUNGRY || w == DYING)) for (int i = 0; i < 6; i++) px(x + q * (i - 3), y - eh - 4 + i / 2);
      if (w == SAD && low) { float f = fmodf(t / 1200.f + (q > 0 ? .5f : 0), 1); oval(x + q * 2, lroundf(y + eh + 1 + f * R * .5f), 1, 2, PAL); }
    }
    if (mad == 2) for (int q = -1; q <= 1; q += 2) for (int i = 0; i < 2; i++) { float f = fmodf(t / 700.f + i * .5f, 1); oval(lroundf(X + q * (R * .8f + f * 5)), lroundf(Y - R * .75f - f * 7), 1 + (f > .5f), 1 + (f > .5f), WHITE); }
    // Mouth.
    int mx = lroundf(X + gx + gazeX * .3f), my = lroundf(Y + R * .3f); float reach = hand == FOOD ? hyp(handX / 3 - mx, handY / 3 - my) : 99;
    bool gape = (hand == FOOD && reach < 26 && now - biteAt > 160) || (anim == EAT && (t / 170) % 2) || feel == TICKLED || (w == TIRED && low && (t / 1000) % 9 == 0) || (feel == NOSE && (t / 200) % 2);
    if (kind == CHICK) {
      int o = gape ? 3 : 0; if (o) px(mx - 4, my - 1, 9, 6);
      for (int i = 0; i < 5; i++) { px(mx - 6 + i, my - 1 - i, 13 - i * 2, 1); px(mx - 6 + i, my + o + i, 13 - i * 2, 1); }
      for (int i = 0; i < 4; i++) { px(mx - 4 + i, my - 1 - i, 9 - i * 2, 1, SHADE); if (i) px(mx - 4 + i, my + o + i, 9 - i * 2, 1, SHADE); }
      if (o) px(mx - 3, my, 7, 3, HEARTS);
    } else {
      px(mx - 2, my - 5, 5, 2, kind == RABBIT ? HEARTS : INK); px(mx - 1, my - 3, 3, 1, kind == RABBIT ? HEARTS : INK); // nose
      if (gape) { oval(mx, my + 3, R * .16f, R * .16f, INK); oval(mx, my + 5, R * .1f, R * .06f, HEARTS); }
      else if (sleep) oval(mx, my + 1, 1, 1, INK);
      else if (low || mad || sickly || feel == EYE_LEFT || feel == EYE_RIGHT || ouch || feel == DIZZY) bow(mx, my + 4, 5, -3);
      else { if (kind == RABBIT) { px(mx - 2, my + 1, 5, 5); px(mx - 1, my + 1, 3, 4, WHITE); px(mx, my + 1, 1, 4); } bow(mx - 3, my - 2, 3, 3); bow(mx + 3, my - 2, 3, 3); }
    }
  }
  static constexpr int APPLE = 6; // the packed lunch: it likes that anywhere, and it gives nothing away
  void dish(int x, int y, int from, int s, int which) {
    static const Dish apple = {"תפוח", "apple", {"......#....", ".....#.##..", "..###.###..", ".#########.", ".##.######.", ".##.######.", ".#########.", "..#######..", "..###.###..", nullptr}};
    const Dish &d = which < DISH_COUNT ? DISHES[which] : apple; int n = 0; while (d.art[n]) n++; int cut = from * n / 4;
    for (int pass = 0; pass < 2; pass++) for (int j = cut; j < n; j++) for (int i = 0; d.art[j][i]; i++) if (d.art[j][i] == '#') {
      int a = x - 5 * s - s / 2 + i * s, b = y - n * s / 2 + j * s; if (pass) dot(a, b, s, s, which == APPLE ? HEARTS : BROWN); else dot(a - 4, b - 4, s + 8, s + 8, WHITE);
    }
  }
  void drawBig() {
    k = 3; ox = oy = 0; bool out = p.place && alive(), moon = out && p.place == MOON; float s = (now - animAt) / 1000.f; 
    if (moon) {
      memset(fb, INK, sizeof fb); for (int i = 0; i < 26; i++) px((i * 37) % 80, (i * 53) % 80, 1, 1, (now / 500 + i) % 5 ? TEXT : MID);
      int r = lroundf(size * 1.12f) + 2, x = lroundf(midX), y = lroundf(midY); oval(x, y, r, r - 2, PAL); oval(x, y, r - 1, r - 3, MID); // its space bubble
    } else if (out) around(p.place);
    if (p.stage == EGG || (anim == HATCH && s < .5f)) {
      float w = anim == SHAKE ? sinf(now / 40.f) * 1.5f : anim == HATCH ? sinf(now / 25.f) * 2 : 0; int x = lroundf(midX + w), y = lroundf(midY), rx = lroundf(size), ry = rx * 6 / 5;
      oval(x, y, rx, ry, INK); oval(x, y, rx - 2, ry - 2, WHITE);
      oval(x - 9, y - 10, 4, 3, BODY); oval(x + 9, y - 6, 4, 3, SHADE); oval(x - 7, y + 12, 5, 3, SHADE); oval(x + 7, y + 13, 3, 2, BODY); oval(x + 3, y - 16, 2, 2, BODY);
      int cracks = p.warmth / 100 * (rx * 2 - 3); for (int i = 0; i < cracks && i < rx * 2 - 3; i++) px(x - rx + 2 + i, y + (i % 6 < 3 ? i % 6 : 6 - i % 6), 1, 2); // the crack grows as it warms
      if (held) for (int i = 0; i < 3; i++) { float f = fmodf(now / 900.f + i / 3.f, 1); heart(i == 0 ? 8 : i == 1 ? 66 : 62, 56 - f * 26, HEARTS); }
      if (p.stage == EGG) { say(words(), TEXT); return; }
    } else bigBody(p.kind, now);
    if (anim == HATCH && s >= .5f && s < 1.7f) { // the two halves of the shell fly apart
      float q = (s - .5f) / 1.2f; for (int j = -1; j <= 1; j += 2) for (int i = 0; i < 38; i++) { int h = 14 * sqrtf(fmaxf(0, 1 - (i - 19) * (i - 19) / 380.f)), z = i % 6 < 3 ? i % 6 : 6 - i % 6; float y = midY + j * (4 + q * 55); if (j < 0) { px(midX - 19 + i, y - h, 1, h + z, WHITE); px(midX - 19 + i, y + z); } else { px(midX - 19 + i, y + z, 1, h, WHITE); px(midX - 19 + i, y + z); } }
    }
    if (p.stage == CHOOSE) { say(words(), TEXT); for (int i = 0; i < 6; i++) { dot(8 + i * 3, 156 - i * 3, 3, 6 + i * 6, INK); dot(229 - i * 3, 156 - i * 3, 3, 6 + i * 6, INK); } return; }
    if (feel == PETTED || feel == HUGGED || anim == HAPPY) for (int i = 0; i < 3; i++) { float f = fmodf(now / 1300.f + i / 3.f, 1); heart((i == 0 ? 6 : i == 1 ? 68 : 61) + sinf(f * 6) * 2, 48 - f * 34, HEARTS); }
    if (p.asleep) { static const char *const z[] = {"####", "..#.", ".#..", "####"}; for (int i = 0; i <= (int)(now / 700) % 3; i++) sprite(z, 58 + i * 5, 20 - i * 6, TEXT); }
    if (p.poop && !out) { static const int at[] = {9, 64, 16, 57}; for (int i = 0; i < p.poop; i++) poo(at[i], i < 2 ? 58 : 64); }
    if (anim == HEAL && s > 1.6f && !bad) { static const char *const plus[] = {".##.", "####", "####", ".##."}; for (int i = 0; i < 4; i++) { float f = fmodf((s - 1.6f) * .6f + i * .25f, 1); sprite(plus, 8 + i * 20, 56 - f * 44, HEARTS); } }
    if (anim == GROW) for (int i = 0; i < 8; i++) { float a = i * (float)M_PI / 4 + s; spark(40 + cosf(a) * 36, 40 + sinf(a) * 36, i % 2); }
    if (anim == EAT) for (int i = 0; i < 5; i++) { float f = fmodf(s * 2 + i * .2f, 1); px(midX + (i - 2) * 6 * f, midY + size * .45f + f * f * 14, 2, 2, BROWN); }
    if (hand == FOOD) dish(lroundf(handX), lroundf(handY), bites, 5, meal);
    if (hand == SPONGE) { for (int i = 0; i < 14 && i < soaped / 60; i++) { int x = midX + cosf(i * 2.4f) * size * .8f * ((i % 3 + 1) / 3.f), y = midY + sinf(i * 2.4f) * size * .75f * ((i % 3 + 1) / 3.f); oval(x, y, 3, 3, MID); oval(x, y, 2, 2, WHITE); } sponge(lroundf(handX), lroundf(handY)); }
    if (p.bandage > 0) dressings();
    if (!out && p.legoN && !p.asleep) for (int i = 0; i < p.legoN; i++) bricksAt(i ? 62 : 8, 69);
    if (hand == NEEDLE) syringe(lroundf(handX / 3), lroundf(handY / 3), fminf(1, near_ / .45f));
    if (out && !hand && !busy() && !p.asleep) toy(p.place, TOY_X, TOY_Y);
    // The wish hangs beside its head; touching it answers it. While it talks, the words are above it.
    if (talking()) say(words(), TEXT);
    else if (Act a = wishAct()) if (!hand && !busy()) { bool on = (now / 500) % 2; disc(192, 50, 21, INK); disc(192, 50, 18, on ? HEARTS : WHITE); icon(a, 192, 50, 3, on ? WHITE : INK); }
    if (need() == LONELY && !talking() && !hand && !busy() && !p.asleep && feel == NOTHING) { disc(192, 50, 21, INK); disc(192, 50, 18, WHITE); k = (now / 500) % 2 ? 5 : 4; ox = 192 - k * 5 / 2; oy = 50 - k * 5 / 2; heart(0, 0, HEARTS); k = 3; ox = oy = 0; } // it wants a cuddle
    if (p.asleep && !busy()) { int y = 236 - lroundf(sunUp); for (int i = 0; i < 9; i++) { float a = (float)M_PI + i * (float)M_PI / 8 + now / 3000.f; dot(120 + cosf(a) * 38 - 3, y + sinf(a) * 38 - 3, 6, 6, GOLD); } disc(120, y, 30, INK); disc(120, y, 27, GOLD); disc(110, y - 12, 3, INK); disc(130, y - 12, 3, INK); }
    else if (!busy()) handles();
  }

  void draw() {
    memset(fb, BG, sizeof fb); turned = false;
    if (game.on) { drawGame(); return; }
    if (anim == AMBULANCE) { drawAmbulance(); return; }
    if ((p.wardN || anim == TREAT) && alive()) { drawWard(); return; }
    if (screen == CARDS) { drawCards(); return; } if (screen == MIRROR) { drawStatus(); return; } if (screen == TRAITING) { drawTraiting(); return; } if (screen == NAMING) { drawNaming(); return; }
    if (screen != HOME) { drawScene(); return; }
    if (p.stage != GONE && !wide()) { drawBig(); return; }
    k = 3; ox = 24; oy = 64; const int f = 38; float s = (now - animAt) / 1000.f; if (!anim) s = 0;
    bool living_ = alive(), bedded = p.asleep, out = p.place && living_, moon = out && p.place == MOON; bool dark = living_ && bedded && !(anim == BED && s < 2);
    if (moon) { memset(fb, INK, sizeof fb); moonscape(f); }
    else if (out && !bedded) scenery(p.place, f);
    else {
      if (bedded && living_) bedroom(dark);
      else if (p.stage != CHOOSE && p.stage != GONE) { if (anim == TOILET) bath(f); else living(f); }
      px(-8, f, 80, 1, MID); for (int x = -6; x < 72; x += 9) px(x, f + 3, 3, 1, MID);
    }
    if (p.stage == GONE || msg) say(words(), TEXT);
    if (p.stage == GONE) {
      px(7, 27, 13, 11); px(8, 25, 11, 2); px(9, 24, 9, 1); px(8, 27, 11, 10, BG); px(9, 25, 9, 2, BG); heart(11, 28);
      static const char *const flower[] = {"##.##", "#...#", ".#.#.", "##.##"}; px(24, 35, 1, 3); px(25, 36); sprite(flower, 22, 31);
      int st = p.was <= BABY ? 6 : p.was == CHILD ? 8 : 11, y = (p.was == ADULT ? 37 : 34) + lroundf(sinf(now / 700.f) * 2);
      for (int i = 0; i < 4; i++) { px(44 - st - 6 + i, y - st - 6 + i, 4, 2, MID); px(44 + st + 3 - i, y - st - 6 + i, 4, 2, MID); }
      body(44, y, {p.kind, p.was, false, false, true, false, false, p.crown, 0, 0}, now);
      int top = y - st * 2 - (p.kind == RABBIT ? 10 : 9); px(40, top, 9, 1); px(39, top + 1); px(49, top + 1); px(40, top + 2, 9, 1);
      label(L("ללטף להתחלה", "Rub to restart"), 120, 190, 2, INK); return;
    }
    if (!out) dirt(p.dirt, -9);
    Look me = self(); float x = bedded || anim ? 32 : 32 + lroundf(sinf(now / 2600.f) * 9); int ground = f;
    if (anim == HEAL) { x = 22; if (s > 1 && s < 1.5f) x += (now / 45) % 2 ? 1 : -1; } else if (me.sick && !bedded && (now / 1000) % 3 == 0) x += (now / 80) % 2;
    if (anim == NO && !bedded) x += lroundf(sinf(s * 22) * 3);
    if (anim == TOILET) {
      float on = ease((s - .3f) / .6f) - ease((s - 2.9f) / .6f); x = 14 + lroundf(28 * on); ground = f - lroundf(on >= .999f ? 8 : on > .05f ? 8 * on + 5 * sinf(on * (float)M_PI) : 0);
      if (s > 1.3f && s < 2.2f) x += (now / 60) % 2;
      px(53, 15, 8, 17); px(54, 16, 6, 15, WHITE); px(55, 18, 2, 1); px(52, 14, 10, 2);
    }
    if (anim == LEAVE) x = 32 + lroundf(56 * ease(s / 1.3f)); if (anim == ARRIVE) x = -24 + lroundf(56 * ease(s / 1.3f));
    bool deck = out && p.place == SKATE; if (deck) ground = f - 4;
    if (p.friendHere && anim != ARRIVE && out && !bedded) {
      if (!anim || anim == HAPPY || anim == NO) x = 18 + lroundf(sinf(now / 1300.f) * 2); if (anim == MEET) x = 18;
      int mx = anim == MEET ? 78 - lroundf(31 * ease(s / 1.2f)) : 47;
      if (moon) bubble(mx, f, 10); body(mx, ground, buddy(), now + 230); if (deck) ledge(mx, f, false);
      if (anim == MEET && s > 1.2f) for (int i = 0; i < 2; i++) heart(31 + i * 3, 16 - fmodf(s * .6f + i * .5f, 1) * 14, HEARTS);
    }
    if (deck && !bedded) ledge(x, f, false);
    if (moon) bubble(x, ground, p.stage == BABY ? 9 : p.stage == CHILD ? 12 : 15);
    me.temper = !me.sick && (!anim || anim == NO) ? temper() : 0;
    if (bedded) sleeper(anim == BED ? s : 9, anim != BED);
    else if (anim != GROW || (int)(s * 8) % 2 || s > 1.4f) body(x + (me.temper == 2 ? (now / 70) % 2 : 0), ground, me, now);
    if (anim == TOILET) {
      px(33, 30, 21, 2); px(35, 32, 17, 3); px(36, 32, 15, 2, WHITE); px(38, 35, 11, 3); px(39, 34, 9, 3, WHITE);
      if (s > 2.6f && s < 3.6f) for (int i = 0; i < 6; i++) { float a = s * 9 + i * 1.05f; px(43 + cosf(a) * 8, 27 + sinf(a) * 2 - (s - 2.6f) * 3, 2, 1, MID); }
      if (s > 3.4f) { spark(5, 18, (now / 130) % 2); spark(24, 14, (now / 130 + 1) % 2); spark(4, 28, (now / 130) % 2); }
    }
    static const int pile[] = {4, 55, 12, 47};
    if (!out) for (int i = 0; i < p.poop; i++) poo(pile[i], f - 5);
    if (bedded && !(anim == BED && s < 3.4f)) { static const char *const z[] = {"####", "..#.", ".#..", "####"}; for (int i = 0; i <= (int)(now / 600) % 3; i++) sprite(z, 44 + i * 6, 14 - i * 5, TEXT); }
    if (anim == HAPPY) { static const int at[] = {8, 50, 43}; for (int i = 0; i < 3; i++) heart(at[i], 22 - fmodf(s * .7f + i * .33f, 1) * 20, moon ? BG : INK); }
    if (!busy()) handles();
  }
};
