// The outings and their games. This file is part of the class in pet.h, which includes it in its body.
// The glass is 80 by 80 cells of 3 pixels here, and every game is played by touching what is on it:
//   rocks   flick up to jump, down to duck      park    the finger is a butterfly net
//   beach   it swims after the finger           moon    press to aim, let go to leap
//   skate   flick up to jump, again for a trick garden  hit the ball from below
//   laser   touch a robot, flick to dodge       bricks  drag to move, tap to turn, flick down to drop

  static constexpr int RX = 22, FLOOR = 57, COLS = 8, ROWS = 14;
  enum Way : uint8_t { TAP, UP, DOWN, LEFT, RIGHT };

  const char *friendName() const {
    const char *n[] = {"", L("הלל", "Hillel"), L("יהונתן", "Yonatan"), L("שניר", "Snir"), L("מיכאל", "Michael"), L("מיכאל", "Michael"), L("איתמר", "Itamar")}; return n[p.place];
  }
  const char *placeLine() const {
    const char *n[] = {"", L("איזה כיף בפארק!", "The park is so much fun!"), L("המים נעימים!", "The water is lovely!"), L("אני על הירח!", "I'm on the moon!"), L("איזה סקייטפארק!", "What a skate park!"), L("כיף בגינה!", "I love this garden!"), L("אף אחד לא יתפוס אותי פה!", "Nobody will catch me here!")}; return n[p.place];
  }
  const char *invitation() const {
    const char *n[] = {"", L("תיגע בפרפר ונשחק!", "Touch the butterfly to play!"), L("תיגע בכריש ונשחק!", "Touch the shark to play!"), L("תיגע בדגל ונשחק!", "Touch the flag to play!"), L("תיגע בסקייט ונשחק!", "Touch the board to play!"), L("תיגע בכדור ונשחק!", "Touch the ball to play!"), L("תיגע ברובוט ונשחק!", "Touch the robot to play!")}; return n[p.place];
  }
  void travel(uint8_t to) { bound = to; p.energy = clamp(p.energy - 3); msg = nullptr; play(LEAVE, 1300); dirtySave = true; }
  // ---- Starting, touching and ending a game.
  void start(uint8_t type) {
    static const uint8_t speeds[] = {42, 0, 26, 36, 42, 0, 0, 0}; memset(&game, 0, sizeof game); Game &g = game;
    g.on = true; g.type = type; g.pal = p.place && p.friendHere; g.speed = speeds[type]; g.gap = type == PARK ? .4f : type == BEACH ? 2 : speeds[type] * 2.4f; // time to read what to do
    g.x = 40; g.y = 40; g.palX = 58; g.time = 25; g.lives = 3; g.lane = 1; g.next = type == GARDEN ? 2.4f : .8f; g.ball = {40, 14, rnd() < .5f ? -7.f : 7.f, 0}; g.bot.kind = 99;
    anim = NONE; later = nullptr; screen = HOME; hand = EMPTY; feel = NOTHING; grip = false;
    const char *how[] = {L("תחליק למעלה לקפוץ, למטה להתכופף!", "Flick up to jump, down to duck!"), L("תתפוס פרפרים עם האצבע!", "Catch butterflies with your finger!"), L("אני שוחה אחרי האצבע!", "I swim after your finger!"), L("תלחץ, תכוון ותשחרר!", "Press, aim and let go!"), L("תחליק למעלה, ושוב באוויר!", "Flick up, then again in the air!"), L("תקפיץ את הכדור!", "Keep hitting the ball up!"), L("תיגע ברובוטים! תחליק הצידה!", "Touch the robots! Flick to dodge!"), L("לגרור, לסובב, להפיל!", "Drag, tap to turn, flick down!")};
    flash(how[type], 3200);
  }
  void gameTouch(int phase) {
    Game &g = game; float x = fx / 3, y = fy / 3;
    if (phase == 0) {
      if (g.over) { if (!hurts() && g.type != BRICKS && now - g.ended > 700) { if (p.energy < 8 || p.sick) { g.on = false; flash(p.sick ? L("כואב לי. קודם תרופה.", "I feel ill. Medicine first.") : L("אין לי כוח. קודם לישון.", "I'm worn out. Sleep first.")); } else start(g.type); } return; }
      grip = true; flicked = false; rootX = gripX = fx; rootY = fy; rootAt = now;
      if (g.type == GARDEN) hitBall(x, y); else if (g.type == LASER) flicked = zap(x, y); else if (g.type == PARK) net(x, y, x, y);
      else if (g.type == BRICKS && fy > 206) quitting = true;
      return;
    }
    if (!grip) return;
    if (phase == 1) {
      if (g.over) return;
      if (g.type == PARK) { net(gripX / 3, gripY / 3, x, y); gripX = fx; gripY = fy; return; }
      if (quitting) { if (startY - fy > 36) { quitting = grip = false; lose(); } return; } // pulled up from the bottom rim
      if (g.type == BRICKS) { while (fx - gripX > 14) { slide(1); gripX += 14; } while (gripX - fx > 14) { slide(-1); gripX -= 14; } }
      if (now - rootAt > 260) { rootX = fx; rootY = fy; rootAt = now; } // a flick is quick: slow drags never add up to one
      float dx = fx - rootX, dy = fy - rootY; if (hyp(dx, dy) < (g.type == BRICKS ? 34 : 20)) return;
      gesture(fabsf(dx) > fabsf(dy) ? dx < 0 ? LEFT : RIGHT : dy < 0 ? UP : DOWN); flicked = true; rootX = fx; rootY = fy; rootAt = now; return;
    }
    grip = quitting = false; if (g.over) return;
    if (g.type == MOON) leap(); else if (!flicked && far <= 14 && now - pressAt < 500) gesture(TAP);
  }
  bool quitting = false;
  bool hurts() const { return game.type == SKATE || game.type == BEACH || game.type == MOON; } // a fall there ends in hospital
  void gesture(Way w) {
    Game &g = game; Rider &r = g.me;
    if (g.type == ROCKS) { if (w == DOWN) { if (r.y > 0) r.vy = -170; else g.duck = .7f; } else if ((w == UP || w == TAP) && r.y <= 0) { r.vy = 117; r.y = .01f; g.duck = 0; } }
    else if (g.type == SKATE) { if (r.air) { if (r.trick <= 0) r.trick = TRICK; } else if (w == UP || w == TAP) { r.vy = 117; r.air = true; r.ramp = false; } }
    else if (g.type == LASER) { if (w == LEFT && g.lane > 0) g.lane--; if (w == RIGHT && g.lane < 2) g.lane++; }
    else if (g.type == BRICKS) { if (w == TAP) turnPiece(); if (w == DOWN && g.piece) { while (fits(g.cells, g.px, g.py + 1)) g.py++; lay(); } }
  }
  void run(float dt) {
    Game &g = game;
    if (g.over) { if (now - g.ended > (hurts() ? 1900 : 2800)) { g.on = false; msg = nullptr; if (hurts()) rescue(); else { if (g.score > 2) play(HAPPY, 1600); react(g.score > 2 ? FUN : BAD); } } return; }
    g.ground += g.speed * dt; g.pop.t -= dt;
    switch (g.type) { case PARK: runPark(dt); break; case BEACH: runBeach(dt); break; case SKATE: runSkate(dt); break; case GARDEN: runGarden(dt); break; case LASER: runLaser(dt); break; case BRICKS: runBricks(dt); break; default: runJump(dt); }
  }
  void lose() {
    Game &g = game; if (g.over) return; g.over = true; g.ended = now; int32_t &b = p.bests[g.type]; if (g.score > b) b = g.score;
    p.fun = clamp(p.fun + fminf(45, 12 + g.score * 4) + (g.pal ? 6 : 0)); p.energy = clamp(p.energy - 4); dirtySave = true;
    if (g.type == BRICKS && g.score) { if (p.legoN < 2) p.legoN++; p.legoFor = 0;
      const char *built[] = {L("מגדל", "tower"), L("ג׳ירפה", "giraffe"), L("רקטה", "rocket"), L("טירה", "castle"), L("רובוט", "robot"), L("מגדלור", "lighthouse"), L("מפלצת", "monster")};
      snprintf(buf, sizeof buf, L("יצא לי %s! %d", "I built a %s! %d"), built[(int)(rnd() * 7) % 7], g.score);
    } else snprintf(buf, sizeof buf, L("%d! השיא: %d", "%d! Best: %d"), g.score, (int)b);
    flash(buf, 5000);
  }
  Item *add(Item o) { for (Item &i : game.items) if (!i.on) { i = o; i.on = true; return &i; } return nullptr; }
  void point(int n) { game.score += n; }
  void burst(float x, float y) { game.pop = {x, y, .4f}; }

  // ---- Rocks at home, craters on the moon.
  static constexpr float LEAP = 160;
  float power() const { return 42 + fminf(1, (now - pressAt) / 550.f) * 58; }
  void leap() { Rider &r = game.me; if (r.y <= 0) { r.vy = power(); r.y = .01f; } }
  void runJump(float dt) {
    Game &g = game; Rider &r = g.me; bool moon = g.type == MOON; float pull = moon ? LEAP : 313, move = g.speed * dt; g.gap -= move; g.duck -= dt;
    if (r.y > 0) { r.y += r.vy * dt; r.vy -= pull * dt; if (r.y <= 0) r.y = r.vy = 0; }
    if (g.gap <= 0) {
      static const float shape[3][2] = {{5, 6}, {4, 9}, {8, 5}}; int s = (int)(rnd() * 3) % 3; Item o = {}; o.x = 86;
      if (moon) o.w = 9 + floorf(rnd() * 9); else if (g.score > 2 && rnd() < .3f) { o.kind = 1; o.w = 9; o.h = 5; } else { o.w = shape[s][0]; o.h = shape[s][1]; }
      add(o); g.gap = g.speed * (moon ? 1.8f + rnd() * .8f : 1.15f + rnd() * .8f);
    }
    if (g.pal) { // the friend runs ahead and always jumps in time, so he shows when to jump
      Rider &q = g.palRide; if (q.y > 0) { q.y += q.vy * dt; q.vy -= pull * dt; if (q.y <= 0) q.y = q.vy = 0; }
      else for (Item &o : g.items) if (o.on && o.x > 48 && o.x - 48 < g.speed * .25f) { q.vy = 85; q.y = .01f; }
    }
    float reach = grown() ? 6 : 4;
    for (Item &o : g.items) if (o.on) {
      o.x -= move; if (o.kind) o.x -= dt * 8;
      if (!o.passed && o.x + o.w < RX - (moon ? 0 : reach)) { o.passed = true; point(1); g.speed = fminf(moon ? 56 : 72, g.speed + 1.4f); }
      bool over_ = o.x < RX + reach && o.x + o.w > RX - reach;
      if (moon ? r.y <= 0 && o.x + 2 < RX && o.x + o.w - 2 > RX : over_ && (o.kind ? r.y < 18 && !(g.duck > 0 && r.y <= 0) : r.y < o.h - 1)) { lose(); return; }
      if (o.x < -30) o.on = false;
    }
  }

  // ---- Skate park: cones are cleared, rails can be landed on, ramps throw it high. Landing in the middle of a trick is a fall.
  static constexpr float TRICK = .34f;
  static bool over(const Item &o, float x, float reach) { return o.on && o.x < x + reach && o.x + o.w > x - reach; }
  bool ride(Rider &k, float x, float reach, float dt, bool mine) {
    Item *rail = nullptr, *ramp = nullptr; for (Item &o : game.items) { if (o.kind == 2 && over(o, x, reach) && k.y >= o.h - 2) rail = &o; if (o.kind == 1 && o.on && o.x <= x && o.x + o.w > x) ramp = &o; }
    float base = ramp ? ramp->h * (x - ramp->x) / ramp->w : rail ? rail->h : 0;
    if (!k.air && k.ramp && !ramp) { k.air = true; k.vy = 120; if (mine) point(1); }
    k.ramp = !k.air && ramp; if (k.ramp) k.y = base;
    if (k.trick > 0) { k.trick -= dt; if (k.trick <= 0) { k.trick = 0; if (mine) { point(2); burst(x, FLOOR - k.y - 14); } } }
    if (k.air) {
      k.y += k.vy * dt; k.vy -= 313 * dt;
      if (k.vy < 0 && k.y <= base) { k.y = base; k.air = false; if (mine) { if (k.trick > 0) return false; if (rail && !rail->passed2) { rail->passed2 = true; point(2); } } }
    } else if (k.y > base) { k.air = true; k.vy = 0; }
    for (Item &o : game.items) if (o.kind != 1 && over(o, x, reach) && k.y < o.h - 2) return false;
    return true;
  }
  void runSkate(float dt) {
    Game &g = game; float move = g.speed * dt; g.gap -= move;
    if (g.gap <= 0) { float d = rnd(); Item o = {}; o.x = 86; if (d < .3f) { o.kind = 1; o.w = 18; o.h = 10; } else if (d < .6f) { o.kind = 2; o.w = 24 + floorf(rnd() * 12); o.h = 8; } else { o.w = 5; o.h = 7; } add(o); g.gap = o.w + g.speed * ((o.kind == 1 ? 1.75f : 1.2f) + rnd() * .8f); }
    for (Item &o : g.items) if (o.on) { o.x -= move; if (!o.passed && o.x + o.w < RX - 6) { o.passed = true; point(1); g.speed = fminf(68, g.speed + 1.2f); } if (o.x < -50) o.on = false; }
    if (g.pal) { // the friend skates ahead, always in time, and throws in tricks
      Rider &k = g.palRide; if (!k.air) for (Item &o : g.items) if (o.on && o.kind != 1 && o.x > 54 && o.x - 54 < g.speed * .22f) { k.air = true; k.vy = 117; if (rnd() < .5f) k.trick = TRICK; break; }
      bool flew = k.air; ride(k, 50, 4, dt, false); if (!flew && k.air && k.vy > 117) k.trick = TRICK;
    }
    if (!ride(g.me, RX, 5, dt, true)) lose();
  }

  // ---- Beach: it swims after the finger. Sharks come from both sides, and pearls are worth a detour.
  static constexpr int SHARK_W = 16;
  void runBeach(float dt) {
    Game &g = game; float tx = g.x, ty = g.y; if (grip) { tx = fx / 3; ty = fy / 3 - 8; } // above the finger, so it can be seen
    float ax = tx - 40, ay = ty - 42, a = hyp(ax, ay); if (a > 28) { tx = 40 + ax * 28 / a; ty = 42 + ay * 28 / a; } if (ty < 21) ty = 21;
    float dx = tx - g.x, dy = ty - g.y, d = hyp(dx, dy), go = fminf(d, 75 * dt); if (d > .1f) { g.x += dx / d * go; g.y += dy / d * go; } if (fabsf(dx) > 1) g.left = dx < 0;
    g.gap -= dt;
    if (g.gap <= 0) {
      Item o = {}; o.kind = 1; bool left = g.score > 4 && rnd() < .4f; o.x = left ? -SHARK_W - 4 : 84; if (g.pal) o.x += left ? -14 : 14;
      o.y = rnd() < .6f ? g.y : 24 + rnd() * 42; o.vx = (left ? 1 : -1) * (g.speed + rnd() * 8); add(o); g.gap = fmaxf(.75f, 1.7f - g.score * .03f) + rnd() * .5f;
    }
    bool pearl = false; for (Item &o : g.items) if (o.on && o.kind == 2) pearl = true;
    if (!pearl && (g.next -= dt) <= 0) { Item o = {}; o.kind = 2; float q = rnd() * 2 * (float)M_PI; o.x = 40 + cosf(q) * 24; o.y = 44 + sinf(q) * 20; add(o); g.next = 1.2f; }
    g.warn = -1; float near = 1e9f;
    for (int i = 0; i < 10; i++) { Item &o = g.items[i]; if (!o.on) continue;
      if (o.kind == 2) { if (hyp(o.x - g.x, o.y - g.y) < 9) { o.on = false; point(1); burst(o.x, o.y); } continue; }
      o.x += o.vx * dt; float mid = o.x + SHARK_W / 2; bool behind = o.vx < 0 ? mid < g.x - 12 : mid > g.x + 12;
      if (behind && !o.passed) { o.passed = true; point(1); g.speed = fminf(52, g.speed + .9f); }
      if (fabsf(mid - g.x) < 12 && fabsf(o.y - g.y) < 8) { lose(); return; }
      if (!behind && fabsf(o.y - g.y) < 10 && fabsf(mid - g.x) < near) { near = fabsf(mid - g.x); g.warn = i; } // only the one heading for it
      if (o.x < -40 || o.x > 110) o.on = false;
    }
    if (!g.pal) g.warn = -1;
  }

  // ---- Park: the finger is a net. Bees cost time.
  void net(float x0, float y0, float x1, float y1) {
    for (Item &o : game.items) if (o.on) {
      float dx = x1 - x0, dy = y1 - y0, l = dx * dx + dy * dy, q = l > 0 ? ((o.x - x0) * dx + (o.y - y0) * dy) / l : 0; q = q < 0 ? 0 : q > 1 ? 1 : q;
      if (hyp(x0 + dx * q - o.x, y0 + dy * q - o.y) > 8) continue;
      o.on = false; burst(o.x, o.y); if (o.kind == 3) { game.time -= 3; flash(L("איי! דבורה!", "Ouch! A bee!"), 1200); } else point(1);
    }
    gripX = fx; gripY = fy;
  }
  void runPark(float dt) {
    Game &g = game; g.time -= dt; g.gap -= dt; if (g.time <= 0) { lose(); return; }
    if (g.gap <= 0) {
      float a = rnd() * 2 * (float)M_PI; Item o = {}; o.x = 40 + cosf(a) * 42; o.y = 34 + sinf(a) * 36; if (o.y > 50) o.y = 50;
      float b = atan2f(32 - o.y, 40 - o.x) + rnd() - .5f, v = 15 + rnd() * 10 + (25 - g.time) * .5f; o.vx = cosf(b) * v; o.vy = sinf(b) * v; o.t = rnd() * 6;
      o.kind = g.time < 19 && rnd() < .22f ? 3 : (int)(rnd() * 3) % 3; add(o); g.gap = .45f + rnd() * .5f;
    }
    float want = grip ? fx / 3 : 40; g.x += (fmaxf(14, fminf(g.pal ? 44 : 66, want)) - g.x) * fminf(1, dt * 5);
    for (Item &o : g.items) if (o.on) {
      o.t += dt; o.x += (o.vx + sinf(o.t * 5) * 12) * dt; o.y += (o.vy + cosf(o.t * 4) * 14) * dt; if (o.y > 52) o.vy = -fabsf(o.vy);
      if (hyp(o.x - 40, o.y - 40) > 50) { o.on = false; continue; }
      if (g.pal && o.kind != 3 && o.y > 34) { float d = o.x - g.palX; if (fabsf(d) < 22) { if (fabsf(d) > 1) g.palX += (d > 0 ? 1 : -1) * 20 * dt; if (fabsf(d) < 6 && o.y > 39) { o.on = false; point(1); burst(o.x, o.y); } } }
    }
    g.palX = fmaxf(50, fminf(68, g.palX));
  }

  // ---- Garden: the ball is hit from below with a finger, and the pet leaps after it to head it.
  void hitBall(float x, float y) {
    Game &g = game; Item &b = g.ball; if (hyp(b.x - x, b.y - y) > 14 || b.t > 0) return;
    kick(b.x - x + rnd() * 4 - 2); g.hopAt = now; g.x = fmaxf(12, fminf(68, b.x));
  }
  void kick(float side) {
    Game &g = game; Item &b = g.ball; float pull = 38 + fminf(50, g.score * 1.8f); b.vy = -sqrtf(2 * pull * fmaxf(12, b.y - 11)); b.vx = fmaxf(-24, fminf(24, side * 2.4f)); b.t = .22f; point(1); burst(b.x, b.y + 5);
    g.willing = g.pal && rnd() > fminf(.65f, .4f + g.score * .01f); // often enough the friend misses
  }
  void runGarden(float dt) {
    Game &g = game; Item &b = g.ball;
    if (!g.score && (g.next -= dt) > 0) return; // the ball waits at first
    b.t -= dt; b.vy += (38 + fminf(50, g.score * 1.8f)) * dt; b.x += b.vx * dt; b.y += b.vy * dt;
    float side = b.y < 40 ? sqrtf(fmaxf(100, 34 * 34 - (b.y - 40) * (b.y - 40))) : 32; if (fabsf(b.x - 40) > side) { b.x = 40 + (b.x > 40 ? side : -side); b.vx = -b.vx; }
    if (now - g.hopAt > 400) g.x += (fmaxf(12, fminf(68, b.x - 6)) - g.x) * fminf(1, dt * 3);
    if (g.pal) { float to = fmaxf(12, fminf(68, b.x + (g.willing ? 0 : 11))), d = to - g.palX; g.palX += (d > 0 ? 1 : -1) * fminf(fabsf(d), 26 * dt); if (g.willing && b.vy > 0 && b.y > 40 && fabsf(b.x - g.palX) < 8) kick(b.x - g.palX + rnd() * 6 - 3); }
    if (b.y > FLOOR - 1) { b.y = FLOOR - 1; lose(); }
  }

  // ---- Laser tag: a touch on a robot zaps it; its beams are dodged with a flick to the side.
  static float laneX(int l) { return 22 + l * 18; }
  static float slotX(int i) { static const uint8_t x[] = {17, 31, 49, 63, 40}; return x[i]; }
  static float slotY(int i) { static const uint8_t y[] = {36, 23, 23, 36, 37}; return y[i]; }
  bool zap(float x, float y) {
    Item *best = nullptr; float d = 11; for (Item &o : game.items) if (o.on && o.kind == 1 && o.t < 8 && hyp(o.x - x, o.y - y) < d) { d = hyp(o.x - x, o.y - y); best = &o; }
    if (!best) return false; shoot(*best, game.x); return true;
  }
  void shoot(Item &o, float from) { o.on = false; point(1); burst(o.x, o.y); game.rayX = from; game.rayT = .14f; }
  void runLaser(float dt) {
    Game &g = game; float to = laneX(g.lane); g.x += (to > g.x ? 1 : -1) * fminf(fabsf(to - g.x), 130 * dt); g.next -= dt; g.safe -= dt; g.rayT -= dt; int n = 0; bool used[5] = {};
    for (Item &o : g.items) if (o.on && o.kind == 1) { n++; used[(int)o.w] = true; }
    if (g.next <= 0 && n < (g.score < 4 ? 1 : g.score < 14 ? 2 : 3)) { int s = (int)(rnd() * 5) % 5; while (used[s]) s = (s + 1) % 5; Item o = {}; o.kind = 1; o.w = s; o.x = slotX(s); o.y = slotY(s); o.t = fmaxf(1.1f, 2.2f - g.score * .035f); add(o); g.next = fmaxf(.4f, 1.1f - g.score * .03f); }
    for (Item &o : g.items) if (o.on) {
      if (o.kind == 1) { o.t -= dt; if (o.t <= 0) { float dx = g.x - o.x, dy = 62 - o.y, d = hyp(dx, dy), v = fminf(62, 36 + g.score * .9f); Item b = {}; b.kind = 2; b.x = o.x; b.y = o.y + 4; b.vx = dx / d * v; b.vy = dy / d * v; add(b); o.t = fmaxf(1.2f, 2.2f - g.score * .035f); } }
      else { o.x += o.vx * dt; o.y += o.vy * dt; if (o.y > 80) o.on = false; else if (g.safe <= 0 && fabsf(o.x - g.x) < 7 && fabsf(o.y - 62) < 7) { o.on = false; g.safe = 1.2f; if (--g.lives <= 0) { lose(); return; } } }
    }
    if (g.pal) { // the friend stands in another lane and shoots now and then
      int l = g.lane == 2 ? 0 : 2; float d = laneX(l) - g.palX; g.palX += (d > 0 ? 1 : -1) * fminf(fabsf(d), 70 * dt); g.time -= dt;
      if (g.time < 21) { g.time = 25; if (rnd() < .6f) for (Item &o : g.items) if (o.on && o.kind == 1) { shoot(o, g.palX); break; } }
    }
  }

  // ---- Bricks.
  bool fits(const int8_t (*c)[2], int x, int y) const { for (int i = 0; i < 4; i++) { int a = x + c[i][0], b = y + c[i][1]; if (a < 0 || a >= COLS || b >= ROWS || (b >= 0 && game.board[b][a])) return false; } return true; }
  void slide(int d) { Game &g = game; if (g.piece && fits(g.cells, g.px + d, g.py)) g.px += d; }
  void turnPiece() {
    Game &g = game; if (!g.piece || g.shape == 1) return; int8_t c[4][2]; for (int i = 0; i < 4; i++) { c[i][0] = -g.cells[i][1]; c[i][1] = g.cells[i][0]; }
    static const int8_t shift[] = {0, 1, -1, 2, -2}; for (int d : shift) if (fits(c, g.px + d, g.py)) { memcpy(g.cells, c, sizeof c); g.px += d; return; }
  }
  void lay() {
    Game &g = game; bool out = false; for (auto &c : g.cells) { int b = g.py + c[1]; if (b < 0) out = true; else g.board[b][g.px + c[0]] = g.piece; }
    g.piece = 0; g.laid++; point(1); int to = ROWS - 1;
    for (int j = ROWS - 1; j >= 0; j--) { bool full = true; for (int i = 0; i < COLS; i++) if (!g.board[j][i]) full = false; if (full) { point(10); burst(40, 11 + j * 4); } else { if (to != j) memcpy(g.board[to], g.board[j], COLS); to--; } }
    for (; to >= 0; to--) memset(g.board[to], 0, COLS);
    if (out) lose();
  }
  void runBricks(float dt) {
    static const int8_t shapes[7][4][2] = {{{-1, 0}, {0, 0}, {1, 0}, {2, 0}}, {{0, 0}, {1, 0}, {0, 1}, {1, 1}}, {{-1, 0}, {0, 0}, {1, 0}, {0, 1}}, {{-1, 0}, {0, 0}, {1, 0}, {1, 1}}, {{-1, 0}, {0, 0}, {1, 0}, {-1, 1}}, {{0, 0}, {1, 0}, {-1, 1}, {0, 1}}, {{-1, 0}, {0, 0}, {0, 1}, {1, 1}}};
    Game &g = game;
    if (!g.piece) { g.shape = (int)(rnd() * 7) % 7; memcpy(g.cells, shapes[g.shape], sizeof g.cells); g.px = 3; g.py = 0; g.piece = 1 + g.laid % 4; g.next = 0; if (!fits(g.cells, 3, 0)) { g.piece = 0; lose(); } return; }
    g.next += dt; if (g.next < fmaxf(.16f, .7f - g.laid * .008f)) return; g.next = 0; if (fits(g.cells, g.px, g.py + 1)) g.py++; else lay();
  }

  // ---- Scenery of the places, on the same grid as the rooms at home: the ground is at f.
  void flower(int x, int f, uint8_t c) { static const char *const s[] = {"##.##", "#...#", ".#.#.", "##.##"}; px(x, f - 3, 1, 3); sprite(s, x - 2, f - 7, c); px(x, f - 5, 1, 1, GOLD); }
  void sun(int x, int y) { oval(x, y, 4, 4, INK); oval(x, y, 3, 3, GOLD); int on = (now / 600) % 2; px(x, y - 7 + on); px(x + 7 - on, y); px(x + 5, y + 5); px(x - 5, y + 5); }
  void ledge(int x, int y, bool spin) { // the skateboard; y is the ground under its wheels
    if (spin) { float a = now / 70.f, dx = cosf(a), dy = sinf(a); for (int i = -7; i <= 7; i++) px(x + dx * i, y - 6 + dy * i * .7f, 2, 1, HEARTS); for (int q = -4; q <= 4; q += 8) px(x + dx * q - dy * 2, y - 6 + dy * q * .7f + dx * 2, 2, 2); return; }
    px(x - 7, y - 3, 15, 1, HEARTS); px(x - 8, y - 4, 1, 1, HEARTS); px(x + 8, y - 4, 1, 1, HEARTS); px(x - 5, y - 2, 2, 2); px(x + 4, y - 2, 2, 2);
  }
  void slideTower(int x, int f) { px(x, f - 20, 2, 20); px(x + 6, f - 20, 2, 20); for (int i = 0; i < 4; i++) px(x, f - 4 - i * 4, 8, 1); px(x - 1, f - 21, 10, 2, HEARTS); for (int i = 0; i < 17; i++) { px(x + 8 + i, f - 19 + i, 1, 2); px(x + 8 + i, f - 17 + i, 1, 2, GOLD); } }
  void scenery(int place, int f) {
    if (place == MOON) { moonscape(f); return; }
    if (place == LASER) {
      for (int i = 0; i < 9; i++) px(i * 10 - 10 + (int)(now / 300) % 2 * 5, 0, 4, 1, i % 2 ? PAL : BLUSH);
      int s = (now / 260) % 4; for (int i = 0; i < 40; i++) px(s < 2 ? -4 + i * 2 : 70 - i * 2, 5 + (s % 2 ? i * .6f : 24 - i * .6f), 2, 1, s % 2 ? HEARTS : PAL);
      px(-2, f - 15, 13, 15, INK); px(-1, f - 14, 11, 13, MID); px(-1, f - 8, 11, 1, INK); px(53, f - 11, 13, 11, INK); px(54, f - 10, 11, 9, MID); oval(50, 12, 5, 5, INK); oval(50, 12, 4, 4, WHITE); oval(50, 12, 2, 2, HEARTS);
    } else if (place == GARDEN) { sun(5, 8); for (int x = -8; x < 72; x += 6) px(x, f - 12, 2, 12, MID); px(-8, f - 9, 80, 1, MID); px(-8, f - 4, 80, 1, MID); slideTower(38, f); px(0, f - 9, 14, 2, BROWN); px(0, f - 5, 14, 2, BROWN); px(1, f - 9, 1, 9); px(12, f - 9, 1, 9); }
    else if (place == SKATE) { for (int x = -8; x < 72; x += 9) px(x, 5, 1, 12, MID); px(-8, 5, 80, 1, MID); px(-8, 11, 80, 1, MID); for (int j = 0; j < 26; j++) { int h = fminf(20, j * j / 17.f); px(46 + j, f - 1 - h, 1, h + 1, MID); px(46 + j, f - 1 - h); } px(0, f - 8, 18, 2, GOLD); px(2, f - 6, 2, 6); px(14, f - 6, 2, 6); }
    else if (place == PARK) { sun(5, 8); px(53, 24, 3, 14, BROWN); oval(54, 17, 9, 9, INK); oval(54, 17, 8, 8, MID); px(50, 14, 2, 2, HEARTS); px(57, 18, 2, 2, HEARTS); px(53, 21, 2, 2, HEARTS); for (int i = 0; i < 10; i++) px(-7 + i * 8, f - 2, 1, 2); flower(4, f, HEARTS); flower(19, f, BLUSH); flower(43, f, WHITE); }
    else if (place == BEACH) { sun(5, 8); px(-8, 30, 80, 60, PAL); for (int x = -8; x < 72; x += 8) px(x + (int)(now / 250) % 8, 33, 4, 1, WHITE); px(-8, f, 80, 40, GOLD); px(54, 17, 1, 21, BROWN); for (int i = 0; i < 5; i++) px(53 - i * 2, 14 + i, i * 4 + 3, 1, i % 2 ? WHITE : HEARTS); }
    px(-8, f, 80, 1, MID);
  }
  // What lies beside the pet in each place: touching it starts the game.
  static constexpr int TOY_X = 40, TOY_Y = 178;
  void toy(int place, int x, int y) {
    static const char *const art[][9] = {
      {"###...###", "####.####", "#########", ".#######.", ".###.###.", "..#...#..", nullptr}, {".......##.....", ".....####.....", "....#####.....", "..##########.#", "##.###########", ".###########.#", "...######.....", nullptr},
      {"#######..", "########.", "#######..", "#........", "#........", "#........", "#........", nullptr}, {"#...........#", ".###########.", "..##.....##..", "..##.....##..", nullptr},
      {"..#####..", ".#######.", "###...###", "##.###.##", "##.###.##", "###...###", ".#######.", "..#####..", nullptr}, {"....#....", "....#....", ".#######.", ".#..#..#.", ".#######.", ".##...##.", ".#######.", ".##...##.", nullptr}};
    static const uint8_t col[] = {BLUSH, MID, HEARTS, HEARTS, INK, GOLD}; const char *const *a = art[place - 1]; int n = 0, w = strlen(a[0]); while (a[n]) n++; y += lroundf(sinf(now / 260.f) * 3);
    for (int pass = 0; pass < 2; pass++) for (int j = 0; j < n; j++) for (int i = 0; i < w; i++) if (a[j][i] == '#') { int q = x - w * 3 / 2 + i * 3, r = y - n * 3 / 2 + j * 3; if (pass) dot(q, r, 3, 3, place == BEACH || place == GARDEN ? INK : col[place - 1]); else dot(q - 3, r - 3, 9, 9, place == LASER || place == MOON ? INK : WHITE); }
  }
  // Behind the big pet, only the rim of the glass shows.
  void around(int place) {
    if (place == PARK) { for (int i = 0; i < 14; i++) { int x = 4 + i * 5; px(x, 70 + (i * 7) % 5, 1, 4, MID); } flower(14, 70, HEARTS); flower(66, 70, WHITE); }
    if (place == BEACH) { for (int j = 0; j < 9; j++) for (int i = 0; i < 6; i++) px(i * 16 + j % 2 * 8 - 8 + (int)(now / 300) % 8, 8 + j * 8, 5, 1, j % 2 ? WHITE : MID); }
    if (place == SKATE) { px(0, 66, 80, 14, MID); px(0, 66, 80, 1); for (int i = 0; i < 6; i++) px(i * 15, 72, 7, 1, BG); }
    if (place == GARDEN) { for (int x = 0; x < 80; x += 7) px(x, 40, 2, 32, WHITE); px(0, 46, 80, 2, WHITE); px(0, 60, 80, 2, WHITE); }
    if (place == LASER) for (int i = 0; i < 24; i++) { float a = i * (float)M_PI / 12; bool on = (now / 180 + i) % 4 == 0; oval(lroundf(40 + cosf(a) * 37), lroundf(40 + sinf(a) * 37), 1, 1, on ? i % 2 ? HEARTS : PAL : MID); }
  }
  void brick(int x, int y, int s, int tone) { static const uint8_t c[] = {HEARTS, GOLD, PAL, SHADE}; dot(x, y, s, s, INK); dot(x + 1, y + 1, s - 2, s - 2, c[(tone - 1) & 3]); dot(x + 3, y + 3, s - 8, 2, WHITE); }

  void cactus(float x, int f) { px(x + 1, f - 9, 2, 9); px(x - 1, f - 6, 2, 1); px(x - 1, f - 8, 1, 2); px(x + 3, f - 5, 2, 1); px(x + 4, f - 7, 1, 2); }

  // ---- The games on the glass.
  void drawShark(int x, int y, bool left, bool danger) {
    static const char *const s[] = {".......#.........", "......###.......#", "..##########...##", ".#.#############.", "################.", "...#########...##", "......##........#"};
    for (int j = 0; j < 7; j++) for (int i = 0; i < 17; i++) if (s[j][i] == '#') px(left ? x + 16 - i : x + i, y - 3 + j, 1, 1, INK);
    for (int i = 5; i < 11; i++) px(left ? x + 16 - i : x + i, y + 2, 1, 1, WHITE);
    if (danger && (now / 140) % 2) { px(x + 6, y - 13, 5, 9, WHITE); px(x + 7, y - 12, 3, 4, HEARTS); px(x + 7, y - 6, 3, 1, HEARTS); }
  }
  void drawButterfly(int x, int y, int kind, uint32_t t) {
    if (kind == 3) { oval(x, y, 3, 2, INK); px(x - 2, y - 1, 1, 3, GOLD); px(x, y - 2, 1, 5, GOLD); px(x + 2, y - 1, 1, 3, GOLD); if ((t / 60) % 2) { px(x - 2, y - 5, 2, 3, WHITE); px(x + 1, y - 5, 2, 3, WHITE); } return; }
    static const char *const w[2][5] = {{"##...##", "###.###", ".#####.", "###.###", ".#...#."}, {".#...#.", ".##.##.", "..###..", ".##.##.", "..#.#.."}}; static const uint8_t c[] = {HEARTS, GOLD, PAL}; const char *const *a = w[(t / 110) % 2];
    rowsAt(a, 5, x - 4, y - 2); rowsAt(a, 5, x - 2, y - 2); rowsAt(a, 5, x - 3, y - 3); rowsAt(a, 5, x - 3, y - 1); rowsAt(a, 5, x - 3, y - 2, c[kind]); px(x, y - 2, 1, 5);
  }
  void drawRobot(const Item &o) {
    int x = o.x, y = o.y; bool ready = o.t < .55f && (now / 70) % 2; px(x - 6, y - 6, 13, 11); px(x - 5, y - 5, 11, 9, ready ? HEARTS : GOLD); px(x - 4, y - 3, 3, 3); px(x + 2, y - 3, 3, 3); px(x - 3, y + 1, 7, 2); px(x, y - 9, 1, 3); px(x - 1, y - 10, 3, 2, ready ? WHITE : HEARTS); px(x - 5, y + 5, 3, 3); px(x + 3, y + 5, 3, 3);
  }
  void beam(float x0, float y0, float x1, float y1, uint8_t c) { int n = hyp(x1 - x0, y1 - y0); for (int i = 0; i <= n; i++) px(x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n, 2, 2, c); }
  void drawGame() {
    Game &g = game; const int f = FLOOR; k = 3; ox = oy = 0; float t = g.ground; Rider &r = g.me;
    Look me = self(); me.run = !g.over; me.air = r.y > 0 || g.over; me.sick = g.over && g.type != PARK && g.type != BRICKS; me.happy = true; me.stage = grown() ? CHILD : BABY; me.crown = false; me.asleep = false; me.temper = 0;
    Look pal = buddy(); pal.run = !g.over; int y = f - lroundf(r.y);
    if (g.type == ROCKS) {
      for (int c = 0; c < 2; c++) { float x = 84 - fmodf(t * .2f + c * 52, 104); px(x + 2, 28, 8, 1, WHITE); px(x, 29, 13, 2, WHITE); }
      px(0, f, 80, 30, MID); px(0, f, 80, 1); for (int i = 0; i < 9; i++) px(82 - fmodf(t + i * 12, 100), f + 4 + i % 2 * 4, 4, 1, BG);
      for (Item &o : g.items) if (o.on) {
        if (o.kind) { int b = f - 17; px(o.x, b, 9, 3); px(o.x - 2, b + 1, 2, 1, GOLD); px(o.x + 1, b, 1, 1, WHITE); if ((now / 120) % 2) px(o.x + 3, b - 4, 4, 4); else px(o.x + 3, b + 3, 4, 3); }
        else if (o.h == 9) cactus(o.x, f); else { px(o.x + 1, f - o.h, o.w - 2, o.h); px(o.x, f - o.h + 2, o.w, o.h - 2); px(o.x + 2, f - o.h + 1, 1, 1, WHITE); }
      }
      me.squat = g.duck > 0 && r.y <= 0; body(RX, y, me, now);
    } else if (g.type == MOON) {
      memset(fb, INK, sizeof fb); for (int i = 0; i < 22; i++) px(82 - fmodf(t * .12f + i * 37, 84), 3 + i * 17 % 50, 1, 1, (now / 400 + i) % 6 ? TEXT : MID);
      oval(58, 26, 7, 7, BG); px(54, 22, 5, 3, MID); px(58, 27, 5, 3, MID); px(0, f, 80, 30, BG); for (int i = 0; i < 7; i++) px(82 - fmodf(t + i * 16, 100), f + 9 + i % 2 * 4, 4, 1, MID);
      for (Item &o : g.items) if (o.on) { px(o.x - 2, f - 1, 3, 1, BG); px(o.x + o.w - 1, f - 1, 3, 1, BG); px(o.x, f, o.w, 6, INK); px(o.x + 2, f + 6, o.w - 4, 2, INK); }
      if (g.pal) { int b = f - lroundf(g.palRide.y); bubble(50, b, 9); pal.air = g.palRide.y > 0; body(50, b, pal, now + 230); }
      bool aim = grip && !g.over && r.y <= 0; if (aim) { float v = power(); for (int i = 1; i < 12; i++) { float s = 2 * v / LEAP * i / 11, h = v * s - LEAP * s * s / 2; px(RX + g.speed * s, f - 4 - h, 2, 2, i == 11 ? HEARTS : GOLD); } }
      me.squat = aim; if (g.over) y = f + 6; bubble(RX, y, grown() ? 12 : 9); body(RX, y, me, now);
    } else if (g.type == SKATE) {
      for (int i = 0; i < 7; i++) px(82 - fmodf(t * .15f + i * 14, 98), 28, 1, 10, MID); px(0, 28, 80, 1, MID); px(0, 33, 80, 1, MID); px(0, f, 80, 30, MID); px(0, f, 80, 1); for (int i = 0; i < 7; i++) px(82 - fmodf(t + i * 16, 112), f + 5 + i % 2 * 5, 6, 1, BG);
      for (Item &o : g.items) if (o.on) {
        if (o.kind == 1) { for (int j = 0; j < o.w; j++) { int h = lroundf(o.h * (j + 1) / o.w); px(o.x + j, f - h, 1, h, GOLD); px(o.x + j, f - h, 1, 2); } }
        else if (o.kind == 2) { px(o.x, f - o.h, o.w, 2, WHITE); px(o.x, f - o.h + 2, o.w, 1); px(o.x + 2, f - o.h + 2, 2, o.h - 2); px(o.x + o.w - 4, f - o.h + 2, 2, o.h - 2); }
        else { px(o.x + 2, f - 7, 1, 2, HEARTS); px(o.x + 1, f - 5, 3, 2, WHITE); px(o.x, f - 3, 5, 2, HEARTS); px(o.x - 1, f - 1, 7, 1); }
      }
      for (int who = g.pal ? 0 : 1; who < 2; who++) {
        Rider &q = who ? r : g.palRide; int x = who ? RX : 50, b = f - lroundf(q.y); if (who && g.over) { body(x, f, me, now); ledge(x + 18, f, false); continue; }
        Look l = who ? me : pal; l.air = true; body(x, b - (q.trick > 0 ? 8 : 4), l, now); ledge(x, b, q.trick > 0); if (!q.air && q.y > 0 && !q.ramp && !g.over) for (int i = 0; i < 4; i++) px(x - 9 - i * 2, b - (int)(now / 50 + i * 2) % 4, 1, 1, GOLD); // grinding sparks
      }
    } else if (g.type == BEACH) {
      px(0, 15, 80, 65, PAL); for (int i = 0; i < 12; i++) px(i * 8 - (int)(now / 200) % 8, 14 + i % 2, 5, 1, WHITE); px(0, 72, 80, 8, GOLD); for (int i = 0; i < 9; i++) px((i * 23 + 5) % 80, 70 - (int)(now / 70 + i * 19) % 50, 1, 2, WHITE); // bubbles
      if (g.pal && !msg) { pal.run = false; body(56, 17, pal, now); px(46, 15, 21, 2, HEARTS); } // on a float, out of the way of the words
      for (Item &o : g.items) if (o.on && o.kind == 2) { oval(o.x, o.y, 3, 3, INK); oval(o.x, o.y, 2, 2, WHITE); px(o.x - 1, o.y - 1, 1, 1, BLUSH); }
      me.stage = BABY; me.run = !g.over; body(lroundf(g.x), lroundf(g.y) + 8, me, now);
      for (int i = 0; i < 10; i++) { Item &o = g.items[i]; if (o.on && o.kind == 1) drawShark(o.x, o.y, o.vx > 0, i == g.warn); }
    } else if (g.type == PARK) {
      px(0, 60, 80, 20, MID); for (int i = 0; i < 16; i++) px(i * 5 + 1, 58 + i % 2, 1, 3, MID); for (int s = 0; s < 2; s++) { int x = s ? 71 : 9; px(x - 1, 36, 3, 24, BROWN); oval(x, 28, 10, 10, INK); oval(x, 28, 9, 9, MID); } flower(20, 68, HEARTS); flower(60, 69, WHITE);
      if (g.pal) body(lroundf(g.palX), 62, pal, now + 230); body(lroundf(g.x), 62, me, now);
      for (Item &o : g.items) if (o.on) drawButterfly(o.x, o.y, o.kind, now + (int)(o.t * 90));
      if (grip && !g.over) { int x = fx / 3, b = fy / 3; oval(x, b, 8, 8, INK); for (int j = -7; j <= 7; j++) { int w = sqrtf(49 - j * j); px(x - w, b + j, w * 2 + 1, 1, WHITE); } for (int i = -6; i <= 6; i += 3) { int w = sqrtf(49 - i * i); px(x - w, b + i, w * 2 + 1, 1, MID); px(x + i, b - w, 1, w * 2 + 1, MID); } beam(x + 6, b + 6, x + 14, b + 14, BROWN); }
      for (int i = 0; i < 60; i++) if (i < g.time * 60 / 25) { float a = i * (float)M_PI / 30 - (float)M_PI / 2; disc(120 + lroundf(cosf(a) * 114), 120 + lroundf(sinf(a) * 114), 3, g.time < 6 ? HEARTS : INK); }
    } else if (g.type == GARDEN) {
      for (int x = 0; x < 80; x += 7) px(x, f - 16, 2, 16, WHITE); px(0, f - 12, 80, 2, WHITE); px(0, f - 5, 80, 2, WHITE); px(0, f, 80, 30, MID); px(0, f, 80, 1); Item &b = g.ball; oval(lroundf(b.x), f + 5, 4, 1, INK); // the shadow shows where it will land
      if (g.pal) { pal.run = fabsf(b.x - g.palX) > 3 && !g.over; body(lroundf(g.palX), f + 4, pal, now); }
      float h = (now - g.hopAt) / 400.f; int up = h < 1 && g.hopAt ? lroundf(sinf(h * (float)M_PI) * 14) : 0; me.air = up || g.over; me.run = !g.over; body(lroundf(g.x), f + 6 - up, me, now);
      int x = lroundf(b.x), z = lroundf(b.y); oval(x, z, 6, 6, INK); oval(x, z, 5, 5, WHITE); float a = g.ball.x * .3f; px(x + cosf(a) * 3 - 1, z + sinf(a) * 3 - 1, 3, 3, HEARTS); px(x - cosf(a) * 3 - 1, z - sinf(a) * 3 - 1, 3, 3, HEARTS);
    } else if (g.type == LASER) {
      for (int i = 0; i < 9; i++) beam(40 + (i - 4) * 5, 44, 40 + (i - 4) * 14, 80, MID); px(0, 44, 80, 1, MID); px(0, 54, 80, 1, MID); px(0, 66, 80, 1, MID);
      for (int i = 0; i < g.lives; i++) heart(31 + i * 7, 70, HEARTS);
      if (g.rayT > 0) beam(g.rayX, 56, g.pop.x, g.pop.y, PAL);
      for (Item &o : g.items) if (o.on && o.kind == 1) drawRobot(o); for (Item &o : g.items) if (o.on && o.kind == 2) { oval(o.x, o.y, 3, 3, HEARTS); oval(o.x, o.y, 1, 1, WHITE); }
      me.stage = BABY; me.run = false; if (g.pal) { pal.run = false; body(lroundf(g.palX), 68, pal, now + 230); px(g.palX + 6, 58, 2, 6, WHITE); }
      if (g.safe <= 0 || g.over || (now / 80) % 2) { body(lroundf(g.x), 68, me, now); px(g.x + 6, 57, 2, 7, WHITE); px(g.x + 6, 56, 2, 1, HEARTS); }
    } else if (g.type == BRICKS) {
      const int X = 72, Y = 32, S = 12; dot(X - 4, Y, COLS * S + 8, ROWS * S + 4, INK); dot(X, Y, COLS * S, ROWS * S, WHITE);
      for (int j = 0; j < ROWS; j++) for (int i = 0; i < COLS; i++) if (g.board[j][i]) brick(X + i * S, Y + j * S, S, g.board[j][i]); else dot(X + i * S + 5, Y + j * S + 5, 2, 2, MID);
      if (g.piece) { int z = g.py; while (fits(g.cells, g.px, z + 1)) z++; for (auto &c : g.cells) if (z + c[1] >= 0) dot(X + (g.px + c[0]) * S + 3, Y + (z + c[1]) * S + 3, 6, 6, MID); for (auto &c : g.cells) if (g.py + c[1] >= 0) brick(X + (g.px + c[0]) * S, Y + (g.py + c[1]) * S, S, g.piece); }
      k = 2; me.stage = BABY; me.run = false; body(20, 76, me, now); k = 3; char n[12]; snprintf(n, sizeof n, "%d", g.score); label(n, 202, 112, g.score > 99 ? 2 : 3, TEXT);
      dot(100, 228, 41, 5, TEXT);
      if (msg && g.over) { dot(24, 88, 192, 62, INK); dot(27, 91, 186, 56, BG); label(msg, 120, 108, 2, TEXT); } else if (msg && now - pressAt < 100000 && g.laid < 1) label(msg, 120, 12, english ? 1 : 1, TEXT);
      return;
    }
    if (g.pop.t > 0) for (int i = 0; i < 8; i++) { float a = i * .785f, q = 4 + (.4f - g.pop.t) * 26; px(g.pop.x + cosf(a) * q, g.pop.y + sinf(a) * q, 2, 2, i % 2 ? GOLD : HEARTS); }
    if (g.over && g.type != PARK && g.type != GARDEN && g.type != BEACH && g.type != LASER) { px(RX + 12, f - 24, 2, 2, GOLD); px(RX + 15, f - 19, 2, 2, GOLD); px(RX - 12, f - 23, 2, 2, GOLD); }
    if (msg) say(msg, TEXT); else { char n[12]; snprintf(n, sizeof n, "%d", g.score); label(n, 120, 12, 4, TEXT); }
  }
