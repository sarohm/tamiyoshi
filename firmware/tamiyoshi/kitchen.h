// Cooking: every dish is made in its own way, by hand. This file is part of the class in pet.h, which includes it in its body.
//   pizza     stretch the dough, spread the sauce, sprinkle the cheese, slide it into the oven
//   falafel   fill the pita, pour tahini        sushi     lay it out, roll it up, slice it
//   pancakes  mix, toss them in the pan, syrup  soup      everything into the pot, and stir
//   salad     chop, chop, pour oil
// It can go wrong: a dish taken out too late, stirred too fast or drowned in syrup is spoiled, and the pet will not touch it.

  enum { PIZZA, FALAFEL, SUSHI, PANCAKE, SOUP, SALAD };
  enum How : uint8_t { PUT, RUB, STIR, CUT, TOSS, ROLL, POUR, BAKE, READY };
  struct Step { How how; const char *things; uint8_t times; Line say; }; // things: which of the dish's ingredients are dragged
  uint8_t at_ = 0; float done_ = 0; bool spent = false; uint32_t serveAt = 0, tossAt = 0, stepAt = 0, movedAt = 0;
  int mess = 0; float pace = 0; Line flaw = {}; float cutAt[3] = {}; // two mishaps spoil a dish
  const Step &step_() const {
    static const Step steps[6][6] = {
      {{RUB, "", 1, {"לרדד את הבצק!", "Stretch the dough!"}}, {RUB, "", 1, {"למרוח רוטב!", "Spread the sauce!"}}, {RUB, "", 1, {"לפזר גבינה!", "Sprinkle the cheese!"}}, {TOSS, "", 1, {"לתנור!", "Bake it!"}}, {BAKE, "", 1, {"לגעת כשזה זהוב!", "Touch it when it's golden!"}}, {READY}},
      {{PUT, "111", 1, {"כדורים לתוך הפיתה!", "Balls into the pita!"}}, {POUR, "2", 1, {"לשפוך טחינה!", "Pour the tahini!"}}, {READY}},
      {{PUT, "0", 1, {"אורז על האצה!", "Rice on the seaweed!"}}, {PUT, "1", 1, {"דג על האורז!", "Fish on the rice!"}}, {ROLL, "", 1, {"לגלגל למעלה!", "Roll it up!"}}, {CUT, "", 3, {"לחתוך!", "Slice it!"}}, {READY}},
      {{PUT, "01", 1, {"קמח וביצה לקערה!", "Flour and egg in the bowl!"}}, {STIR, "", 1, {"לערבב!", "Mix it!"}}, {TOSS, "", 2, {"להחליק למעלה ולהפוך!", "Flick up to flip it!"}}, {POUR, "2", 1, {"לשפוך סירופ!", "Pour the syrup!"}}, {READY}},
      {{PUT, "012", 1, {"הכול לסיר!", "All into the pot!"}}, {STIR, "", 1, {"עכשיו לערבב!", "Now stir it round!"}}, {READY}},
      {{CUT, "", 3, {"לחתוך את העגבנייה!", "Chop the tomato!"}}, {CUT, "", 3, {"לחתוך את המלפפון!", "Chop the cucumber!"}}, {POUR, "2", 1, {"לשפוך שמן זית!", "Pour the olive oil!"}}, {READY}}};
    return steps[meal][at_];
  }
  void beginStep(int i) {
    at_ = i; done_ = 0; stepAt = tossAt = now; pace = 0; put_ = 0; propN = 0; held_ = -1; const Step &s = step_();
    if (s.how == READY) { serveAt = now + 1100; return; }
    int n = strlen(s.things); for (int j = 0; j < n; j++) prop(s.things[j] - '0', n == 1 ? 190 : n == 2 ? 74 + j * 92 : 54 + j * 66, n == 3 && j == 1 ? 82 : 88);
    if (!msg || msgUntil < now + 900 || !mess) flash(L(s.say.he, s.say.en), 2600); // a mishap is read first
  }
  void stepDone() { spent = true; beginStep(at_ + 1); } // the next step waits for a new touch
  void one() { spent = true; tossAt = now; done_ += 1.f / step_().times; if (done_ > .99f) stepDone(); }
  void mishap(int much, const char *he, const char *en, const char *tasteHe, const char *tasteEn) { mess += much; flaw = {tasteHe, tasteEn}; flash(L(he, en), 1800); }
  // The finger moved d pixels.
  void work(float d) {
    float v = d * 1000 / fmaxf(15, now - movedAt); movedAt = now; pace += (v - pace) * .4f; if (spent) return; How how = step_().how; bool on = hyp(fx - 120, fy - 140) < 76;
    if ((how == RUB || how == STIR) && on) {
      if (how == STIR && pace > 1000) { pace = 0; tossAt = now; mishap(1, "לאט! זה נשפך!", "Slowly! It's spilling!", "חצי מזה נשפך!", "Half of it spilled!"); return; }
      done_ += d / (how == RUB ? 800 : 1000); if (done_ >= 1) stepDone();
    }
    if (how == CUT && on && fabsf(fy - startY) > 48) { // side by side, not twice in one spot
      float x = (fx + startX) / 2; int n = lroundf(done_ * 3); bool same = false; for (int i = 0; i < n; i++) if (fabsf(cutAt[i] - x) < 12) same = true;
      if (same) { spent = true; tossAt = now; mishap(1, "לא באותו מקום!", "Not the same spot!", "זה מעוך לגמרי!", "It's all squashed!"); } else { cutAt[n] = x; one(); }
    }
    if (how == TOSS && startY - fy > 40) {
      if (meal == PANCAKE) { uint32_t t = now - tossAt; if (t < 1500) mishap(1, "מוקדם מדי!", "Too soon!", "זה לא מבושל!", "It's raw!"); else if (t > 5500) mishap(1, "זה נשרף!", "It's burning!", "זה שרוף!", "It's burnt!"); }
      one();
    }
    if (how == ROLL && fy < stirY) {
      if (pace > 700) { pace = 0; done_ = 0; spent = true; mishap(1, "לאט! זה נפתח!", "Slowly! It came undone!", "זה מתפרק!", "It's falling apart!"); return; }
      done_ += (stirY - fy) / 190; if (done_ >= 1) stepDone();
    }
  }
  // Things that go on by themselves: pouring, until the finger lifts, and baking, until it is taken out.
  void simmer(float dt) {
    How how = step_().how;
    if (how == POUR && pouring()) { done_ += dt * .5f; if (done_ > 1.45f) { mishap(2, "זה יותר מדי!", "That's too much!", "זה שוחה ברוטב!", "It's swimming in it!"); stepDone(); } }
    if (how == BAKE && now - stepAt > 8500) takeOut();
  }
  void takeOut() {
    uint32_t t = now - stepAt; if (t < 500) return;
    if (t < 3000) mishap(2, "עוד לא מוכן!", "It wasn't ready!", "זה לא אפוי!", "It's raw!"); else if (t > 6500) mishap(2, "זה נשרף!", "It burned!", "זה שרוף!", "It's burnt!");
    stepDone();
  }
  void letGo() { if (step_().how == POUR && done_ > .75f) stepDone(); }
  float baked() const { return step_().how == BAKE ? (now - stepAt) / 1000.f : 0; }
  bool pouring() const { return held_ >= 0 && fabsf(props[held_].x - 120) < 62 && props[held_].y < 165; }

  // ---- Drawing, in cells of 3 pixels. The food is around (40, 48).
  void ringed(int x, int y, int rx, int ry, uint8_t c) { oval(x, y, rx + 1, ry + 1, INK); oval(x, y, rx, ry, c); }
  void flames(int x, int y, int n) { for (int i = 0; i < n; i++) px(x + i * 4, y - (int)(now / 110 + i) % 3 * 2, 2, 5 + (now / 90 + i) % 3, i % 2 ? HEARTS : GOLD); }
  void scatter(int n, float r, int size, uint8_t c) { for (int i = 0; i < n; i++) { float a = i * 2.4f, q = sqrtf((i + .5f) / 40) * r; oval(40 + lroundf(cosf(a) * q), 48 + lroundf(sinf(a) * q * .8f), size, size, c); } }
  void sliced(int y, int rx, int ry, int cuts, uint8_t c, uint8_t in) { // a round thing cut into upright slices
    for (int x = -rx; x <= rx; x++) {
      int part = (x + rx) * (cuts + 1) / (2 * rx + 1), h = lroundf(ry * sqrtf(1 - (float)x * x / ((rx + 1) * (rx + 1)))), at = 40 + x + part * 3 - cuts * 3 / 2;
      bool edge = x == -rx || x == rx || (cuts && ((x + 1 + rx) * (cuts + 1) / (2 * rx + 1) != part || (x - 1 + rx) * (cuts + 1) / (2 * rx + 1) != part));
      px(at, y - h - 1, 1, h * 2 + 3); if (h > 0) px(at, y - h, 1, h * 2 + 1, edge && cuts ? in : c);
    }
  }
  void pot(uint8_t body_, uint8_t soup, int bits, bool hot) {
    int x = 40, y = 47; if (hot) flames(24, 64, 9);
    if (hot) { oval(x - 22, y + 4, 4, 3, INK); oval(x + 22, y + 4, 4, 3, INK); }
    px(x - 20, y, 41, 14, INK); oval(x, y + 13, 20, 5, INK); px(x - 18, y, 37, 13, body_); oval(x, y + 12, 18, 4, body_); oval(x, y, 21, 7, INK); oval(x, y, 19, 5, soup);
    float turn = done_ * 15; for (int i = 0; i < bits; i++) { float a = turn + i * 1.05f; oval(x + lroundf(cosf(a) * 12), y + lroundf(sinf(a) * 3), 2, 1, i % 3 == 0 ? HEARTS : i % 3 == 1 ? GOLD : WHITE); }
  }
  void spoon() { int x = held ? fx / 3 : 50, y = held ? fy / 3 : 47; x = x < 24 ? 24 : x > 56 ? 56 : x; y = y > 50 ? 50 : y < 44 ? 44 : y; for (int i = 0; i < 24; i++) px(x + i * .4f, y - i, 3, 1, BROWN); oval(x, y, 3, 1, BROWN); }
  void drawCooking() {
    How how = step_().how; int n = at_; bool ready = how == READY; int cuts = how == CUT ? lroundf(done_ * 3) : 0;
    px(0, 66, 80, 14, meal == SALAD ? BROWN : MID); px(0, 66, 80, 1);
    bool burnt = mess >= 2 && !strcmp(flaw.en, "It's burnt!");
    if (how == BAKE) { // through the oven door
      float t = baked(); px(12, 24, 56, 42); px(14, 26, 52, 38, MID); px(19, 32, 42, 26); px(20, 33, 40, 24, HEARTS); px(20, 45, 40, 12, SHADE); ringed(40, 49, 15, 4, t < 3 ? WHITE : t < 6.5f ? GOLD : BROWN); for (int i = 0; i < 5; i++) px(29 + i * 5, 48 + i % 2 * 2, 2, 1, HEARTS);
      flames(22, 54, 10); px(24, 28, 32, 2, INK); if (t > 6) for (int i = 0; i < 5; i++) { float u = fmodf(now / 1000.f + i * .2f, 1); px(26 + i * 7 + sinf(u * 6) * 2, 32 - u * 14, 3, 2, INK); }
    } else if (meal == PIZZA) {
      if (n == 3) { px(14, 20, 52, 12); px(16, 22, 48, 8, HEARTS); flames(20, 25, 11); }
      float r = n ? 20 : 9 + done_ * 11; int y = 48; ringed(40, y, r, r * .85f, burnt ? BROWN : n ? SHADE : WHITE); if (n) oval(40, y, 18, 15, burnt ? SHADE : WHITE);
      if (n >= 1) scatter(n == 1 ? done_ * 40 : 40, 15, 3, HEARTS); if (n >= 2) scatter(n == 2 ? done_ * 40 : 40, 15, 1, burnt ? BROWN : GOLD);
      if (n == 3 && (now / 400) % 2) { for (int i = 0; i < 6; i++) px(40 - i, 38 + i, i * 2 + 1, 1); px(38, 44, 5, 12); } // up it goes
    } else if (meal == FALAFEL) {
      ringed(40, 52, 20, 13, SHADE); ringed(40, 44, 17, 4, BROWN); for (int i = 0; i < (n ? 3 : put_); i++) { ringed(29 + i * 11, 41, 5, 5, BROWN); px(27 + i * 11, 38, 2, 2, SHADE); }
      for (int y = 45; y < 49; y++) { int w = y == 45 ? 16 : 18; px(40 - w, y, w * 2 + 1, 1, SHADE); }
      float q = n == 1 ? fminf(1, done_) : n > 1; for (int i = 0; i < q * 14; i++) px(22 + i * 2.6f, 37 + i % 2 * 4, 4, 2, WHITE);
      for (int i = 0; i < 6; i++) px(26 + i * 5, 54 + i % 2 * 4, 2, 1, BROWN);
    } else if (meal == SUSHI) {
      if (n < 3) {
        for (int i = 0; i < 12; i++) px(18, 30 + i * 3, 44, 2, SHADE); int low = n == 2 ? 62 - lroundf(done_ * 24) : 62; px(22, 32, 36, low - 32, INK);
        if (n >= 1 && low > 39) { px(24, 36, 32, low - 38, WHITE); for (int y = 38; y < low - 3; y += 3) for (int x = 26; x < 55; x += 4) px(x + y % 2 * 2, y, 1, 1, MID); }
        if (n == 2 && low > 50) px(23, 47, 34, 4, BLUSH);
        if (n == 2 && done_ > .02f) { int h = 5 + done_ * 5; px(20, low - 2, 40, h + 2); px(21, low, 38, 1, PAL); }
      } else for (int i = 0; i < 4; i++) { // a roll, then four pieces
        int c = ready ? 3 : cuts, gap = 0; for (int j = 0; j < 3; j++) if (j < c) gap += j < i ? 3 : 0; int x = 20 + i * 10 + gap - c * 3 / 2;
        if (ready) { ringed(x + 5, 50, 5, 6, INK); oval(x + 5, 50, 4, 5, WHITE); oval(x + 5, 50, 2, 2, BLUSH); } else { px(x, 43, 10, 14); px(x, 45, 10, 1, PAL); if (i < c || (i && i <= c)) px(i < c ? x + 9 : x, 45, 1, 10, WHITE); }
      }
    } else if (meal == PANCAKE) {
      if (n < 2) { pot(WHITE, n || put_ ? GOLD : MID, 0, false); if (n == 1) { for (int i = 0; i < 9; i++) { float a = done_ * 15 + i * .5f; px(40 + cosf(a) * (4 + i), 47 + sinf(a) * (1 + i * .3f), 3, 1, WHITE); } spoon(); } }
      else if (n == 2) {
        flames(26, 64, 8); float age = (now - tossAt) / 1000.f, u = done_ > 0 ? fminf(1, age / .7f) : 1, up = sinf(u * (float)M_PI) * 22; ringed(40, 56, 21, 5, INK); oval(40, 55, 19, 4, MID); px(60, 54, 20, 3, BROWN);
        ringed(40, 53 - lroundf(up), 14, 1 + lroundf(fabsf(cosf(u * 2 * (float)M_PI)) * 2), age > 5.5f ? BROWN : done_ > 0 && u > .5f ? SHADE : GOLD);
        if (u >= 1 && age > 1.5f && age <= 5.5f) for (int i = 0; i < 5; i++) px(30 + i * 5, 52 + (int)(now / 200 + i * 2) % 3, 2, 1, WHITE); // bubbles: time to flip
        if (age > 5) for (int i = 0; i < 4; i++) { float q = fmodf(now / 1000.f + i * .25f, 1); px(28 + i * 8, 46 - q * 18, 3, 2, INK); }
      } else {
        ringed(40, 62, 24, 3, WHITE); for (int i = 0; i < 3; i++) { ringed(40, 58 - i * 6, 16, 4, mess >= 2 ? BROWN : SHADE); oval(40, 57 - i * 6, 15, 3, GOLD); }
        float q = ready ? 1 : fminf(1.4f, done_); if (q > 0) { oval(40, 45, 3 + q * 10, 1 + q * 2, BROWN); for (int i = 0; i < 5; i++) px(29 + i * 5, 46, 2, q * (6 + i * 5 % 9), BROWN); }
      }
    } else if (meal == SOUP) {
      pot(PAL, n || put_ ? SHADE : MID, n ? 6 : put_ * 2, n > 0); if (n == 1) spoon(); if (n) for (int i = 0; i < 4; i++) { float u = fmodf(now / 1200.f + i * .25f, 1); px(26 + i * 9 + sinf(u * 7) * 2, 38 - u * 18, 2, 2, WHITE); }
    } else if (n < 2) {
      px(12, 60, 56, 5); px(13, 61, 54, 3, SHADE); if (n == 0) { sliced(47, 12, 12, cuts, HEARTS, BLUSH); if (!cuts) { px(36, 33, 9, 2, MID); px(40, 31, 1, 3, MID); } } else sliced(52, 19, 6, cuts, MID, WHITE);
      if (now - tossAt < 180) { for (int i = 0; i < 26; i++) px(52 - i * .2f, 30 + i, 2, 1, WHITE); px(51, 22, 4, 9, INK); } // the knife
    } else {
      for (int i = 0; i < 11; i++) { float a = i * 2.4f; ringed(40 + lroundf(cosf(a) * (4 + i)), 45 + lroundf(sinf(a) * 3), 3, 2, i % 2 ? HEARTS : MID); }
      for (int y = 0; y < 16; y++) { int w = lroundf(22 * sqrtf(1 - y * y / 300.f)); px(40 - w, 47 + y, w * 2 + 1, 1); px(41 - w, 47 + y, w * 2 - 1, 1, y == 0 || y == 15 ? INK : WHITE); }
      float q = ready ? 1 : done_; for (int i = 0; i < q * 12; i++) px(24 + i * 7 % 32, 42 + i % 3 * 2, 2, 1, GOLD);
    }
    if (how == POUR && pouring()) { const Prop &o = props[held_]; uint8_t c = meal == FALAFEL ? WHITE : meal == PANCAKE ? BROWN : GOLD; for (float y = o.y / 3 + 6; y < 46; y += 3) px(o.x / 3 + (int)(now / 80 + (int)y) % 3 - 1, y, 2, 3, c); }
    for (int i = 0; i < propN; i++) if (!props[i].used) ingredient(meal, props[i].kind, props[i].x, props[i].y);
    if (how != PUT && !ready) for (int i = 0; i < done_ * 30 && i < 45; i++) { float a = i * (float)M_PI / 15 - (float)M_PI / 2; disc(120 + lroundf(cosf(a) * 113), 120 + lroundf(sinf(a) * 113), i < 30 ? 4 : 6, i < 30 ? HEARTS : INK); } // a full circle is enough
    if (how == STIR && now - tossAt < 700 && mess) for (int i = 0; i < 8; i++) { float u = (now - tossAt) / 700.f; px(40 + (i - 3.5f) * (3 + u * 5), 44 - sinf(u * (float)M_PI) * (8 + i % 3 * 4), 3, 2, meal == SOUP ? SHADE : GOLD); }
    if (!msg && !ready && !held && now - touched > 2500) say(L(step_().say.he, step_().say.en), TEXT); // a reminder of what comes next
    if (held_ >= 0) { const Line &l = PARTS[meal][props[held_].kind]; label(L(l.he, l.en), 120, 203, 2, meal == SALAD ? WHITE : TEXT); }
  }
