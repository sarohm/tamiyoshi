// Runs the pet on a computer and writes each screen as a picture: ./sim <output folder>
// ./sim <output folder> he runs it in Hebrew (add 1 to 4 for one part); ./sim <output folder> random <seed> presses the screen at random instead.
#include <cstdlib>
#include <string>
#define private public // the tests also read every sentence there is
#include "../tamiyoshi/pet.h"
#undef private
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
static void flick(int x, int y, int dx, int dy) { down(x, y); move(x + dx, y + dy, .1); up(); }
static void pull() { down(120, 224); move(120, 160, .2); up(); run(.2); }                 // up from the bottom rim: the rooms, or the places when out
static bool pick(int card) { for (int i = 0; i < 12 && t.card() != card; i++) { flick(170, 120, -90, 0); run(.6); } if (t.card() != card) return false; tap(120, 120); return true; }
static bool room(int r) { pull(); return t.where() == CARDS && pick(r); }
static void drag(int i, int x, int y) { int a, b, c; bool u; t.propAt(i, a, b, c, u); down(a, b); move(x, y, .35); up(); }
enum { KITCHEN = 20, TOYBOX, BATHROOM, BEDROOM, CABINET, OUTSIDE, LUNCH, MEAL = 40, LEGO_BOX = 9 };
static void cook(int dish, bool pictures = false, bool badly = false) { // makes it the way a person would, a step at a time, or as clumsily as one can
  room(KITCHEN); run(.2); pick(MEAL + dish); run(.3); int step = -1, go = 0, n = 0; bool half = false; auto snap = [&](const char *w) { char b[24]; snprintf(b, 24, "k%s-%d-%d%s", badly ? "x" : "", dish, t.at_, w); if (pictures) shot(b); };
  for (; t.where() == COOKING && go < 90; go++) {
    auto &s = t.step_(); if (t.at_ != step) { step = t.at_; half = false; n = 0; run(!pictures || badly ? .3 : s.how == Tamiyoshi::READY ? .5 : 1); snap(""); if (t.where() != COOKING) break; }
    if (s.how == Tamiyoshi::READY) { run(.5); continue; }
    if (s.how == Tamiyoshi::PUT) { for (int i = 0; i < t.propCount() && t.at_ == step; i++) if (!t.props[i].used) drag(i, 120, 145); }
    else if (s.how == Tamiyoshi::BAKE) { run(badly ? 7 : 3); snap("h"); tap(120, 150); }
    else if (s.how == Tamiyoshi::RUB || s.how == Tamiyoshi::STIR) { bool wild = badly && s.how == Tamiyoshi::STIR && t.mess < 2; down(wild ? 70 : 155, 145); for (int i = 0; i < (wild ? 5 : 14) && t.at_ == step; i++) if (wild) move(i % 2 ? 70 : 170, 145, .06); else move(120 + cosf(i * .7) * 38, 146 + sinf(i * .7) * 22, .07); if (!half) snap("h"); half = true; up(); }
    else if (s.how == Tamiyoshi::CUT) { int x = 90 + 30 * (badly && n < 3 ? 0 : badly ? n - 3 : n); n++; flick(x, 100, 0, 70); if (!half) snap("h"); half = true; run(.3); }
    else if (s.how == Tamiyoshi::TOSS) { if (dish == 3 && !badly) { run(1.8); if (!half) snap("b"); } flick(120, 160, 0, -60); if (t.at_ == step && !half) { run(.1); snap("h"); } half = true; if (!badly) run(.3); }
    else if (s.how == Tamiyoshi::ROLL) { down(120, 185); if (badly && t.mess < 2) move(120, 60, .1); else move(120, 100, .4); if (!half) snap("h"); half = true; up(); }
    else { int x, y, c; bool u; t.propAt(0, x, y, c, u); down(x, y); for (int i = 0; i < 30 && t.at_ == step && (badly || t.done_ < 1); i++) { move(i % 2 ? 140 : 100, 100, .2); if (i == 5) snap("h"); } up(); }
  }
}
static void bite() { down(120, 200); move(120, 172, .3); run(2); up(); run(.3); }
static void ready() { t.p.food = t.p.fun = t.p.energy = 70; t.p.health = 100; t.p.sick = false; t.p.poopIn = 2 * H; t.p.holding = 0; t.p.dirt = 0; t.p.poop = 0; t.p.anger = 0; t.p.sinceOut = 0; t.p.legoFor = 0; t.p.placeFor = 0; t.p.sinceCuddle = 0; }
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
// Plays one round with nothing but a finger, for up to the given time. Returns the score.
static int bot(float seconds, const char *name) {
  bool d = false; uint32_t end = clk + seconds * 1000; int shots = 0; int X = 120, Y = 150; uint32_t begun = clk; int left = 0;
  auto press = [&](int x, int y) { t.touch(true, X = x, Y = y); d = true; }; auto lift = [&] { t.touch(false, X, Y); d = false; };
  auto go = [&](int dx, int dy) { if (d) lift(); press(120, 130); for (int i = 1; i < 4; i++) { t.touch(true, 120 + dx * i / 3, 130 + dy * i / 3); } X = 120 + dx; Y = 130 + dy; lift(); };
  while (clk < end && t.playing() && !t.round().over) {
    const Game &g = t.round(); if (left > 0) left--;
    if (g.type == ROCKS) { for (auto &o : g.items) if (o.on && g.me.y <= 0 && o.x > 22 && o.x - 28 < g.speed * .14f && !left) { go(0, o.kind ? 45 : -45); left = 14; break; } }
    if (g.type == SKATE) { if (!g.me.air) { for (auto &o : g.items) if (o.on && o.kind != 1 && o.x > 24 && o.x - 27 < g.speed * .16f && !left) { go(0, -45); left = 10; break; } } else if (g.me.trick <= 0 && g.me.vy > 60) go(0, -45); }
    if (g.type == MOON) { const Item *n = nullptr; for (auto &o : g.items) if (o.on && o.x + o.w > 22 && (!n || o.x < n->x)) n = &o; if (n && g.me.y <= 0) { if (!d && n->x - 22 < g.speed * .45f) { press(120, 150); } else if (d && n->x - 22 < g.speed * .08f + 1) lift(); } }
    if (g.type == PARK) { const Item *n = nullptr; for (auto &o : g.items) if (o.on && o.kind != 3 && hypotf(o.x - 40, o.y - 40) < 36) n = &o; if (n) { if (!d) press(n->x * 3, n->y * 3); else { X += (n->x * 3 - X) / 2; Y += (n->y * 3 - Y) / 2; t.touch(true, X, Y); } } else if (d) lift(); }
    if (g.type == BEACH) { // of a few spots to swim to, the one with no shark on the way, and near a pearl
      float best = 1e9, X1 = 40, Y1 = 42; for (int a = 0; a < 25; a++) { float gx = 22 + a % 5 * 9, gy = 24 + a / 5 * 10, cost = hypotf(gx - 40, gy - 44) * .1f, x = g.x, y = g.y; for (float s = 0; s < 1.1f; s += .06f) { float d = hypotf(gx - x, gy - y), go = fminf(d, 4.5f); if (d > .1f) { x += (gx - x) / d * go; y += (gy - y) / d * go; } for (auto &o : g.items) if (o.on && o.kind == 1 && fabsf(o.x + 8 + o.vx * s - x) < 15 && fabsf(o.y - y) < 10) cost += 100 * (1.2f - s); } for (auto &o : g.items) if (o.on && o.kind == 2) cost += hypotf(o.x - gx, o.y - gy) * .5f; if (cost < best) { best = cost; X1 = gx; Y1 = gy; } }
      if (!d) press(120, 150); X = X1 * 3; Y = Y1 * 3 + 24; t.touch(true, X, Y); }
    if (g.type == GARDEN) { if (d) lift(); else if (g.ball.vy > 0 && g.ball.y > 40) press(g.ball.x * 3, g.ball.y * 3 + 12); }
    if (g.type == LASER) { if (d) lift(); else { bool dodge = false; for (auto &o : g.items) if (o.on && o.kind == 2 && o.y > 40 && fabsf(o.x + o.vx * (62 - o.y) / o.vy - g.x) < 9 && !left) dodge = true; if (dodge) { go(g.lane ? -45 : 45, 0); left = 12; } else for (auto &o : g.items) if (o.on && o.kind == 1 && !(left % 6)) { press(o.x * 3, o.y * 3); break; } } }
    if (g.type == BRICKS && g.piece && !left) { int k = rnd() % 5; if (k < 2) go(k ? 34 : -34, 0); else if (k == 2) tap(120, 120); else flick(120, 80, 0, 70); left = 8; }
    t.frame(clk += 33);
    if ((clk - begun > 1200 && shots == 0) || (clk - begun > 6500 && shots == 1)) shot((std::string("g-") + name + (shots ? "-2" : "-1")).c_str()), shots++;
  }
  if (d) lift(); int score = t.round().score; run(.5); shot((std::string("g-") + name + "-end").c_str()); return score;
}
static bool played(int g) { return t.playing() && t.round().type == g; }
static void nurse(bool pictures) { // the right cure on each wound
  for (int i = 0; i < 4 && t.p.wardN; i++) { run(1); if (!t.p.wardN) break; int x, y; t.woundAt(x, y); if (pictures && !i) { shot("w-ward"); int a, b, c; bool u; int wrong = (t.p.ward[0] + 1) % 6; t.propAt(wrong, a, b, c, u); down(a, b); move(x, y, .4); shot("w-tool"); up(); run(.2); shot("w-wrong"); check(t.p.cured == 0, "the wrong cure does nothing"); run(3); t.woundAt(x, y); }
    drag(t.p.ward[0], x, y); run(.6); if (pictures) shot(i ? "w-cured-2" : "w-cured-1"); run(1.6); if (pictures && !t.inWard()) shot("w-thanks"); run(1.5); }
}
static void sentences() { // every sentence there is, on the smallest and the largest figure, in both languages
  for (int e = 0; e < 2; e++) { t.english = e; int was = t.cutOff;
    auto one = [&](const Line &l) { const char *q = e ? l.en : l.he; if (!q) return; t.msg = nullptr; t.flash(q); t.screen = HOME; int before = t.cutOff; t.frame(clk += 1); if (t.cutOff > before) printf("  too long: %s\n", q); };
    for (auto &r : TRAITS) for (auto &l : r) one(l); for (auto &r : RANTS) for (auto &m : r) for (auto &l : m) one(l);
    for (int a = 0; a < DISH_COUNT; a++) for (int b = 0; b < DISH_COUNT; b++) if (a != b) { t.meal = a; t.p.dish = b; t.p.found = b % 2; t.p.tried = rnd(); t.refuseMeal(); int before = t.cutOff; t.frame(clk += 1); if (t.cutOff > before) printf("  too long: %s\n", t.buf); }
    for (int a = 0; a < DISH_COUNT; a++) { t.meal = t.p.dish = a; t.p.found = false; t.p.food = 20; t.feed(); t.frame(clk += 1); if (t.cutOff > was) printf("  too long: %s\n", t.buf); }
    check(t.cutOff == was, e ? "every English sentence fits" : "every Hebrew sentence fits"); }
}
static int part = 0; // 0 plays everything; 1 to 4 play one part, so they can run side by side
static bool in(int i) { return !part || part == i; }
static void grownPet() { if (!part) return; t.p.stage = CHILD; t.p.kind = CAT; t.p.age = 2 * H; t.p.traits = 31; t.p.found = true; t.p.dish = 0; strcpy(t.p.name, t.english ? "Tamalulli" : "טמלולי"); ready(); run(3); }
int main(int n, char **v) {
  setbuf(stdout, nullptr); dir = v[1]; t.rnd32 = rnd; if (n > 3 && !strcmp(v[2], "random")) return randomly(atoi(v[3])); bool he = n > 2 && !strcmp(v[2], "he"); if (he) t.english = false; if (n > 3) part = atoi(v[3]);
  t.begin(nullptr, 0); int dish = 0; float was = 0; if (!in(1)) grownPet(); else {
  run(1); shot("01-chick"); down(180, 120); move(60, 120, .2); up(); run(1); check(t.p.kind == CAT && t.p.stage == CHOOSE, "a swipe shows the next animal"); tap(120, 140); run(1); check(t.p.stage == EGG && t.p.kind == CAT, "a tap picks it"); shot("04-egg");
  down(80, 150); for (int i = 0; i < 16 && t.p.stage == EGG; i++) { move(160, 150, .4); move(80, 150, .4); } check(t.p.stage == BABY, "rubbing hatches the egg"); run(.4); shot("06-hatch"); up(); run(2.5);
  check(t.where() == TRAITING, "a new pet asks what it is like"); shot("t-1"); down(120, 130); move(175, 130, .2); shot("t-2-yes"); up(); run(.1); check(t.picked != 0, "right is yes"); uint16_t had = t.picked; int at = t.traitNow(); flick(120, 130, -60, 0); check(t.picked == had && t.traitNow() != at, "left is no"); shot("t-3");
  for (int i = 0; i < 4; i++) { flick(120, 130, 60, 0); run(.1); } check(Tamiyoshi::countBits(t.p.traits) == 5, "five traits"); run(3); check(t.where() == NAMING, "then its name"); shot("n-1");
  { down(196, 60); for (int i = 0; i < 12; i++) { float a = -.7f + i * .15f; move(120 + cosf(a) * 104, 120 + sinf(a) * 104, .06); if (i == 5) shot("n-2-turn"); } up(); run(.5); check(t.atTop() != 0, "the wheel turns with the finger");
    int want[] = {he ? 21 : 19, 0, he ? 12 : 12}; for (int w : want) { int n = t.letters(), off = ((w - t.atTop()) % n + n) % n; float a = off * 2 * M_PI / n - M_PI / 2; tap(120 + cosf(a) * 106, 120 + sinf(a) * 106); run(.6); check(t.atTop() == w, "a touched letter comes to the top"); tap(120, 130); run(.3); }
    shot("n-3"); tap(120, 130); check(t.spelledN == 4, "a touch adds a letter"); flick(120, 130, -50, 0); check(t.spelledN == 3, "a swipe aside erases"); for (int i = 0; i < 9; i++) tap(120, 130); check(t.spelledN == 8, "eight letters at most"); shot("n-4-long"); for (int i = 0; i < 5; i++) flick(120, 130, 50, 0); flick(120, 140, 0, -50); check(!strcmp(t.p.name, he ? "תאם" : "Tam") && t.where() == HOME, "a swipe up is done"); run(.4); shot("n-5"); run(3); }
  shot("t-5"); check(t.where() == HOME && !t.p.found, "its favourite food is a secret");
  down(120, 14); move(120, 70, .2); up(); run(.1); shot("n-6-mirror"); tap(120, 36); check(t.where() == NAMING, "the name can be changed"); flick(120, 140, 0, -50); check(!strcmp(t.p.name, he ? "תאם" : "Tam"), "no letters keep the old name"); run(3); dish = t.p.dish;
  calm(); run(2); shot("07-idle"); check(!t.roaming(), "it fills the screen by default");
  down(120, 60); move(120, 110, .6); move(120, 60, .6); move(120, 110, .6); check(t.feels() == PETTED, "slow strokes are petting"); calm();
  down(90, 170); for (int i = 0; i < 6; i++) { move(150, 170, .12); move(90, 170, .12); } check(t.feels() == TICKLED, "quick rubbing tickles"); calm();
  t.p.energy = 40; down(120, 120); run(4.2); check(t.p.asleep, "a tired one falls asleep in the hand"); up(); run(3); shot("11-asleep"); tap(120, 215); check(t.p.asleep, "a tap on the sun is not enough"); run(.2); shot("11b-hint"); down(120, 220); move(120, 185, .2); shot("11c-sun"); move(120, 140, .2); up(); check(!t.p.asleep, "pulling the sun up wakes it");
  t.p.stage = CHILD; t.p.age = 2 * H; calm(); tap(120, 145); check(t.feels() == NOSE, "nose"); calm(); tap(88, 114); check(t.feels() == EYE_LEFT, "eye"); calm(); t.shaken(); run(.5); check(t.feels() == DIZZY, "shaking"); calm();
  // wanting attention
  t.p.traits = 0b11111; ready(); t.p.sinceCuddle = 1795; run(3); check(t.need() == IDLE, "not yet"); run(4); check(t.need() == LONELY, "after half an hour it wants to be petted"); shot("u-ask"); run(6); shot("u-heart"); t.wishAt = clk - 40100; run(.3); shot("u-again"); run(6);
  down(120, 90); move(120, 130, .5); check(t.need() == LONELY, "one stroke is not enough"); shot("u-stroke"); for (int i = 0; i < 14 && t.need() == LONELY; i++) { move(120, 90, .5); move(120, 150, .5); } check(t.need() == IDLE, "a good cuddle is"); run(.3); up(); shot("u-thanks"); calm();
  t.p.sinceCuddle = 1801; t.p.energy = 90; run(1); down(120, 120); run(4.5); up(); check(t.p.sinceCuddle < 5, "so is a hug"); calm(); t.p.traits = 1 << T_LOVING; t.p.sinceCuddle = 1300; check(t.need() == LONELY, "a loving pet asks sooner"); t.p.traits = 0b11111; calm();
  // the rims
  down(120, 14); move(120, 70, .2); up(); run(.1); check(t.where() == MIRROR, "pulled down: how it is doing"); shot("s-status"); tap(120, 120); check(t.where() == HOME, "a touch closes it"); down(8, 120); move(70, 120, .2); up(); check(t.where() == CARDS, "from the side: the rooms"); for (int i = 0; i < 6; i++) { run(.8); char b[20]; snprintf(b, 20, "c-room-%d", t.card() - KITCHEN); shot(b); flick(170, 120, -90, 0); } run(41); check(t.where() == HOME, "cards close by themselves"); calm();
  // food
  t.p.food = 20; run(1); shot("18-hungry"); run(6); shot("19-hungry-quiet"); tap(192, 50); run(.4); check(t.where() == CARDS && t.card() >= MEAL, "the wish opens the menu"); for (int i = 0; i < 6; i++) { char b[20]; snprintf(b, 20, "c-meal-%d", t.card() - MEAL); shot(b); flick(170, 120, -90, 0); run(.7); } run(41);
  for (int m = 0; m < 6; m++) { ready(); cook(m, true); check(t.hand == FOOD && t.meal == m && !t.mess, DISHES[m].en); run(16); calm(); }
  for (int m = 0; m < 6; m++) { ready(); t.p.dish = m; t.p.food = 40; cook(m, true, true); char b[20]; snprintf(b, 20, "kx-%d-hand", m); run(.2); shot(b); check(t.hand == FOOD && t.mess >= 2, "it can be spoiled"); down(120, 200); move(120, 172, .3); run(.6); up(); run(.2); snprintf(b, 20, "kx-%d-yuck", m); shot(b); check(t.p.food <= 40 && t.anim == REFUSE, "and is not eaten"); run(5); calm(); } t.p.dish = dish;
  ready(); room(KITCHEN); run(.2); pick(MEAL + 4); run(.4); drag(1, 220, 30); run(.6); check(t.put_ == 0, "a thing let go elsewhere goes back"); down(120, 224); move(120, 160, .2); up(); check(t.where() == HOME, "cooking can be left"); calm();
  { // finding the favourite by trying
    t.p.found = false; t.p.tried = 0; t.p.dish = dish; t.p.food = 20; run(1); shot("f-hungry"); down(120, 14); move(120, 70, .2); up(); run(.1); shot("f-mirror"); tap(120, 120); run(.3);
    int tries = 0; for (int m = (dish + 1) % 6; !t.p.found && tries < 7; m = (m + 1) % 6) { ready(); t.p.food = 20; cook(m); bite(); tries++; if (tries == 1) { shot("f-nope"); check(t.p.tried == 1 << m && t.p.food < 25, "a wrong guess is remembered"); run(4); ready(); t.p.food = 20; cook(m); bite(); shot("f-again"); room(KITCHEN); run(.2); while (t.card() != MEAL + m) { flick(170, 120, -90, 0); run(.6); } shot("f-card"); down(120, 224); run(41); up(); } if (t.p.found) { check(m == dish && tries == 6, "the favourite is found by trying"); shot("f-found"); } run(5); calm(); }
    check(t.p.found, "found"); room(KITCHEN); run(.2); while (t.card() != MEAL + dish) { flick(170, 120, -90, 0); run(.6); } shot("f-card-found"); run(41); calm(); down(120, 14); move(120, 70, .2); up(); run(.1); shot("f-mirror-found"); tap(120, 120); run(.3);
    Pet old = t.p; old.secret = false; Tamiyoshi *u = new Tamiyoshi; u->rnd32 = rnd; u->begin(&old, clk); check(u->p.dish != old.dish && u->p.dish < DISH_COUNT && !u->p.found && u->p.traits == old.traits, "an older pet gets a new secret and keeps the rest"); delete u; }
  t.p.food = 20; cook((dish + 1) % 6); check(t.hand == FOOD, "a made meal is in the hand"); run(.3); shot("20-food"); was = t.p.food; down(120, 200); move(120, 172, .3); run(.5); up(); run(.3); shot("k-refused"); check(t.p.food <= was, "it refuses what is not its favourite"); calm(); t.p.food = 20; cook(dish); was = t.p.food; bite(); check(t.p.food > was + 15, "and eats its favourite"); shot("k-ate"); run(3); calm();
  // washing, toilet, medicine, bed
  t.p.dirt = 85; t.p.poop = 2; run(1); check(room(BATHROOM), "bathroom"); run(.2); shot("b-bath"); drag(1, 100, 150); check(t.hand == SPONGE, "the sponge onto the pet"); down(120, 200); for (int i = 0; i < 40 && t.hand == SPONGE; i++) { move(160, 90 + i % 5 * 18, .2); move(80, 100 + i % 5 * 18, .2); if (i == 2) shot("b-foam"); } up(); check(t.p.dirt < 1 && !t.p.poop, "washed"); calm();
  t.p.poopIn = 0; run(1); shot("26-toilet-need"); run(6); tap(192, 50); run(.2); drag(0, 174, 120); run(1); shot("26b-toilet"); check(t.p.poopIn > H, "carried to the toilet"); calm();
  t.p.sick = true; run(1.5); shot("27-sick"); room(CABINET); run(.5); down(200, 190); move(130, 130, .4); run(.7); check(!t.p.sick, "medicine carried to it heals"); up(); calm(); room(CABINET); run(.5); down(200, 190); move(130, 130, .4); run(1); check(t.p.sick, "needless medicine makes ill"); calm(); room(CABINET); run(.3); tap(120, 226); check(t.hand == EMPTY, "it can be put away"); calm();
  t.p.energy = 10; run(1.5); shot("31-tired"); room(BEDROOM); run(.4); shot("b-bed"); drag(0, 165, 140); run(2.8); shot("32-bed"); run(4); check(t.p.asleep, "carried to bed"); down(120, 220); move(120, 140, .2); calm();
  bool roamed = false; for (int i = 0; i < 160 && !roamed; i++) { ready(); run(1); roamed = t.roaming(); } check(roamed, "now and then it is in its room"); run(1); shot("33-room"); tap(120, 120); calm();
  }
  if (in(2)) { // games at home, tidying
  for (int i = 0; i < 2; i++) { room(TOYBOX); run(.3); if (!i) shot("c-game-bricks"); pick(BRICKS); run(.3); check(played(BRICKS), "bricks"); printf("     bricks: %d\n", bot(i ? 8 : 60, i ? "bricks-b" : "bricks")); if (!t.round().over) { down(120, 225); move(120, 170, .2); up(); check(t.round().over, "pulling up ends it"); } t.game.score = 1; run(4); if (t.p.legoN < i + 1) t.p.legoN = i + 1; calm(); }
  shot("l-lego"); t.p.legoFor = 2000; run(1); shot("l-messy"); check(t.need() == MESSY, "bricks left out are a mess"); room(TOYBOX); run(.6); pick(LEGO_BOX); run(.3); check(t.where() == TIDYING, "tidying"); shot("l-tidy"); for (int i = 0; i < t.propCount() && t.where() == TIDYING; i++) { drag(i, 120, 180); if (i == 3) shot("l-tidy-2"); } check(!t.p.legoN, "all in the box"); calm();
  room(TOYBOX); run(.3); pick(ROCKS); run(.2); printf("     rocks: %d\n", bot(40, "rocks")); check(t.round().score > 2, "jumping can be played"); run(4); calm();
  }
  if (part) check(!t.cutOff, "every sentence so far fits");
  // the places
  static const char *name[] = {"home", "park", "beach", "moon", "skate", "garden", "laser"}; int hurts = 0; bool pictured = false;
  for (int g = PARK; g <= LASER; g++) { if (!in(g <= MOON ? 2 : 3)) continue; bool met = false, alone = false, drawn = false; int best = 0;
    for (int go = 0; go < 9 && !(met && alone); go++) { ready(); if (t.p.place != g) { if (t.p.place) pull(); else { room(OUTSIDE); } run(.4); if (!drawn) { while (t.card() != g) { flick(170, 120, -90, 0); run(.7); } shot((std::string("c-") + name[g]).c_str()); drawn = true; } pick(g); } run(3.9); if (t.p.friendHere && !met) shot((std::string("p-") + name[g] + "-meet").c_str()); run(9); if (t.p.place != g) { check(false, "arrived"); printf("     place %d screen %d anim %d ward %d sick %d energy %.0f health %.0f\n", t.p.place, t.where(), t.anim, t.p.wardN, t.p.sick, t.p.energy, t.p.health); shot("x-lost"); break; } if (!go) shot((std::string("p-") + name[g]).c_str()); if (!go) { ready(); while (!t.roaming()) { t.p.fun = t.p.food = 70; run(.5); } run(1); shot((std::string("p-") + name[g] + "-wide").c_str()); tap(120, 100); run(1); ready(); run(3); }
      bool pal = t.p.friendHere; tap(40, 178); run(.1); if (!played(g)) { check(false, "touching the toy starts the game"); break; } int sc = bot(45, (std::string(name[g]) + (pal ? "-pal" : "")).c_str()); if (sc > best) best = sc; (pal ? met : alone) = true;
      if (g == BEACH || g == MOON || g == SKATE) { while (t.playing() && !t.round().over) run(.5); run(2.6); if (!pictured) shot("w-ambulance"); run(1); if (!pictured) shot("w-ambulance-2"); run(2.8); if (!t.p.wardN || t.p.place) check(false, "a fall ends in hospital"); else hurts++; nurse(!pictured); if (t.p.wardN || !t.p.bandage) check(false, "cured and sent home"); if (!pictured) { run(3); shot("w-home"); } pictured = true; calm(); }
      else { while (t.playing()) run(.5); calm(); pull(); pick(INDOORS); run(4); if (t.p.place) check(false, "home again"); calm(); } }
    printf("     %s: best %d\n", name[g], best); check(best > 2, "the game can be played with a finger"); check(met && alone, "the friend is there some of the time"); }
  if (part != 1 && part != 4) check(hurts > 1, "falls end in hospital, cures end them");
  if (in(4)) {
  for (int g = PARK; g <= LASER; g++) { t.start(g); run(3.4); check(!t.round().over, "there is time to read what to do"); run(g == LASER ? 1.2 : .3); shot((std::string("v-") + name[g]).c_str()); run(1.2); shot((std::string("v-") + name[g] + "-2").c_str()); t.game.on = false; t.anim = NONE; t.msg = nullptr; t.p.wardN = 0; calm(); } // what a player sees before touching
  room(OUTSIDE); run(.3); pick(PARK); run(6); t.p.food = 30; pull(); run(.3); shot("c-lunch"); pick(LUNCH); was = t.p.food; run(.4); shot("f-apple"); bite(); check(t.p.food > was + 15, "a packed lunch"); calm(); pull(); pick(INDOORS); run(5); calm();
  for (int k = 0; k < 3; k++) { t.p.kind = k; t.p.stage = ADULT; t.p.age = 80 * H; t.p.crown = true; calm(); while ((clk / 1000) % 30 != 20) run(.5); shot(k == 0 ? "38-chick" : k == 1 ? "39-cat" : "40-rabbit"); }
  sentences(); t.english = !he; calm();
  t.p.energy = 0; t.p.asleep = false; t.speedup = 600; run(20); t.speedup = 1; check(t.p.stage == GONE && t.p.cause == 2, "three hours with no energy is the end"); run(1); shot("44-gone"); tap(120, 120); check(t.p.stage == GONE, "a tap does not start again"); down(80, 150); for (int i = 0; i < 6 && t.p.stage == GONE; i++) { move(160, 150, .3); move(80, 150, .3); } up(); check(t.p.stage == CHOOSE, "stroking does");
  tap(120, 140); t.speedup = 600; uint32_t from = clk; while (t.p.stage != GONE && clk - from < 300000) run(1); printf("untouched pet lived %.1f hours\n", t.p.age / H); check(!t.cutOff, "every sentence fits");
  }
  printf("%d failed\n", bugs); return bugs != 0;
}
