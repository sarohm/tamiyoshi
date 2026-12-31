// The rooms, the cards that lead to them, the hospital and getting to know a new pet. This file is part of the
// class in pet.h, which includes it in its body. There are no buttons: things are leafed through, dragged and rubbed.

  enum : uint8_t { ROOMS, GAMES, PLACES, MEALS };
  enum Room : uint8_t { KITCHEN = 20, TOYBOX, BATHROOM, BEDROOM, CABINET, OUTSIDE, LUNCH, MEAL = 40 };

  // ---- Cards fill the glass and are leafed through with a finger; a touch goes in.
  const char *menuName(int d) const { static const char *const en[] = {"Pizza", "Falafel", "Sushi", "Pancakes", "Soup", "Salad"}; return L(DISHES[d].name, en[d]); }
  const char *cardName(int c) const {
    if (c >= MEAL) return menuName(c - MEAL);
    if (c >= KITCHEN) { const char *n[] = {L("מטבח", "Kitchen"), L("צעצועים", "Toys"), L("אמבטיה", "Bathroom"), L("לישון", "Bedroom"), L("תרופות", "Medicine"), L("לצאת", "Go out"), L("לאכול", "Lunch box")}; return n[c - KITCHEN]; }
    if (deck == GAMES) return c == ROCKS ? L("לקפוץ", "Jumping") : c == BRICKS ? L("לגו", "Bricks") : L("לסדר", "Tidy up");
    const char *n[] = {L("הביתה", "Home"), L("לפארק", "Park"), L("לים", "Beach"), L("לירח", "Moon"), L("לסקייט", "Skate park"), L("לגינה", "Garden"), L("ללייזר", "Laser tag")}; return n[c];
  }
  int cards(uint8_t *o) const {
    int n = 0;
    if (deck == ROOMS) for (int i = KITCHEN; i <= OUTSIDE; i++) o[n++] = i;
    if (deck == GAMES) { o[n++] = BRICKS; o[n++] = ROCKS; if (p.legoN) o[n++] = LEGO_BOX; }
    if (deck == PLACES) { if (p.place) { o[n++] = LUNCH; o[n++] = INDOORS; } for (int i = PARK; i <= LASER; i++) if (i != p.place) o[n++] = i; }
    if (deck == MEALS) for (int i = 0; i < DISH_COUNT; i++) o[n++] = MEAL + i;
    return n;
  }
  static constexpr int LEGO_BOX = 9;
  int cardNow() const { uint8_t o[12]; int n = cards(o); return o[((int)lroundf(cardPos) % n + n) % n]; }
  void openCards(uint8_t d) { deck = d; cardPos = cardTo = 0; leafing = false; enter(CARDS); }
  void enter(Screen s) { screen = s; hand = EMPTY; feel = NOTHING; msg = later = nullptr; held_ = -1; propN = 0; stirred = 0; put_ = 0; entered = now; }
  void cardTouch(int phase) {
    if (phase == 0) { leafing = true; cardBase = cardTo; return; }
    if (!leafing) return;
    float dx = fx - startX; if (phase == 1) { cardPos = cardBase - dx / 190; return; }
    leafing = false;
    if (far > 14) { cardTo = cardBase + (dx < -28 ? 1 : dx > 28 ? -1 : 0); return; }
    int c = cardNow(); screen = HOME;
    if (c >= MEAL) { if (!p.dishAsked) { p.dish = c - MEAL; p.dishAsked = true; dirtySave = true; play(HAPPY, 1600); flash(L("זה המאכל שאני הכי אוהב!", "That's my favourite food!"), 3000); } else startCooking(c - MEAL); return; }
    if (c == LUNCH) { press(A_FEED); return; }
    if (c >= KITCHEN) { static const Act does[] = {A_FEED, A_PLAY, A_TOILET, A_SLEEP, A_HEAL, A_OUT}; if (c == BATHROOM) startBath(); else press(does[c - KITCHEN]); return; }
    if (deck == GAMES) { if (c == LEGO_BOX) press(A_TIDY); else if (c == BRICKS && p.legoN >= 2) { play(NO, 900); flash(L("אין מקום לעוד לגו. קודם לסדר.", "No room for more bricks. Tidy up first."), 4000); } else start(c); return; }
    travel(c);
  }

  // ---- Things that are dragged. A thing that is let go in the wrong spot goes back to where it was.
  struct Prop { float x, y, hx, hy; uint8_t kind; bool used; };
  Prop props[8]; int propN = 0, held_ = -1, put_ = 0; float stirred = 0; uint8_t meal = 0; uint32_t entered = 0;
  void prop(uint8_t kind, float x, float y) { props[propN++] = {x, y, x, y, kind, false}; }
  bool inWard() const { return p.wardN && alive() && !anim; }
  bool scene() const { return screen != HOME || inWard(); }
  void sceneTouch(int phase) {
    if (screen == CARDS && !inWard()) { cardTouch(phase); return; }
    if (screen == MIRROR) { if (phase == 0) { screen = HOME; swallow = true; } return; }
    if (screen == TRAITING) { if (phase == 2) judge(fx - startX); return; }
    if (phase == 0) {
      held_ = -1; leaving = !inWard() && startY > 205; float best = 34;
      for (int i = 0; i < propN; i++) if (!props[i].used) { float d = hyp(props[i].x - fx, props[i].y - fy); if (d < best) { best = d; held_ = i; } }
      if (held_ >= 0) leaving = false; else if (startX < 24 || startX > 216) leaving = !inWard();
      return;
    }
    if (phase == 1) {
      if (leaving) { if (startY - fy > 36 || fabsf(fx - startX) > 44) { leaving = false; enter(HOME); swallow = true; } return; }
      if (held_ >= 0) { props[held_].x = fx; props[held_].y = fy; }
      else if (screen == COOKING && put_ >= 3 && hyp(fx - 120, fy - 150) < 70) { stirred += hyp(fx - stirX, fy - stirY) < 60 ? hyp(fx - stirX, fy - stirY) : 0; if (stirred > 900) { hand = FOOD; bites = 0; handX = 120; handY = 180; screen = HOME; swallow = true; roamAt = now; flash(L("מוכן! תביא לי לפה!", "Ready! Bring it to my mouth!"), 3000); } }
      stirX = fx; stirY = fy; return;
    }
    leaving = false; if (held_ < 0) return; int i = held_; held_ = -1; drop_(i);
  }
  float stirX = 0, stirY = 0; bool leaving = false, swallow = false;
  void drop_(int i) {
    Prop &o = props[i];
    if (inWard()) { float x, y; wound(p.ward[0], x, y); if (hyp(o.x - x * 3, o.y - y * 3) > 40) return; heals = o.kind; if (o.kind != p.ward[0]) { o.x = o.hx; o.y = o.hy; p.fun = clamp(p.fun - 3); play(NO, 900); flash(L("לא, זה לא יעזור לי.", "No, that won't help me.")); return; } o.x = o.hx; o.y = o.hy; play(CURE, 1700); flash(L("אהה, זה עזר!", "Ahh, that helped!"), 1700); return; }
    if (screen == COOKING && hyp(o.x - 120, o.y - 140) < 62) { o.used = true; if (++put_ == 3) flash(L("עכשיו לערבב!", "Now stir it round!"), 3000); return; }
    if (screen == BATH) { if (o.kind == 0 && hyp(o.x - 174, o.y - 130) < 50) { sit(); return; } if (o.kind == 1 && hyp(o.x - props[0].x, o.y - props[0].y) < 48) { takeSponge(); return; } }
    if (screen == BEDSIDE && o.x > 105 && hyp(o.x - 160, o.y - 140) < 62) { screen = HOME; bed(); return; }
    if (screen == TIDYING && hyp(o.x - 120, o.y - 178) < 50) { o.used = true; if (++put_ == propN) { p.legoN = 0; p.legoFor = 0; p.energy = clamp(p.energy - 6); screen = HOME; dirtySave = true; play(HAPPY, 2000); flash(L("הכול מסודר.", "All tidy."), 2000); react(CLEANED); } }
  }
  void sceneFrame(float dt) {
    if (p.stage >= BABY && alive() && !anim && !game.on && !p.asleep && !p.wardN && screen == HOME && !hand) {
      if (!p.traits) { enter(TRAITING); picked = 0; traitAt = (int)(rnd() * TRAIT_COUNT) % TRAIT_COUNT; } else if (!p.dishAsked) { openCards(MEALS); }
    }
    if (inWard() && propN != 6) { enter(HOME); static const uint8_t at[6][2] = {{30, 118}, {44, 168}, {88, 204}, {152, 204}, {196, 168}, {210, 118}}; for (int i = 0; i < 6; i++) prop(i, at[i][0], at[i][1]); }
    if (screen == CARDS && !leafing) cardPos += (cardTo - cardPos) * fminf(1, dt * 12);
    for (int i = 0; i < propN; i++) if (i != held_ && !props[i].used) { float q = fminf(1, dt * 9); props[i].x += (props[i].hx - props[i].x) * q; props[i].y += (props[i].hy - props[i].y) * q; }
    bool must = screen == TRAITING || (screen == CARDS && deck == MEALS && !p.dishAsked); // a new pet waits for these answers
    if (screen != HOME && !must && now - touched > (screen == MIRROR ? 8000 : 40000)) screen = HOME;
  }

  // ---- What is done in each room.
  void startCooking(uint8_t dish) { enter(COOKING); meal = dish; int o = (int)(rnd() * 3) % 3; for (int i = 0; i < 3; i++) prop((i + o) % 3, 54 + i * 66, i == 1 ? 54 : 74); flash(L("לגרור הכול לסיר!", "Drag it all into the pot!"), 2600); }
  void startBath() { enter(BATH); prop(0, 92, 142); prop(1, 44, 96); flash(L("לשירותים או להתרחץ?", "The toilet or a wash?"), 2600); }
  void sit() { if (p.poopIn > 1.2f * H) { play(NO, 900); flash(L("אני לא צריך עכשיו.", "I don't need to go.")); return; } screen = HOME; emptied(); p.fun = clamp(p.fun + 5); play(TOILET, 4400); flash(L("רגע... אני באמצע.", "One moment... I'm busy."), 2600); afterwards(L("אחחח, הרבה יותר טוב.", "Ahh, much better."), 2600); dirtySave = true; }
  void takeSponge() { enter(HOME); hand = SPONGE; handX = 120; handY = 196; roamAt = now; flash(L("תשפשף אותי!", "Rub me all over!"), 2500); }
  void bed() { p.asleep = true; dirtySave = true; play(BED, 4200); flash(L("לילה טוב...", "Good night..."), 4200); }
  void startBedside() { enter(BEDSIDE); prop(0, 62, 142); flash(L("תגרור אותי למיטה", "Drag me to bed"), 2600); }
  void startTidying() { enter(TIDYING); static const uint8_t at[8][2] = {{48, 92}, {90, 70}, {146, 76}, {192, 98}, {34, 134}, {120, 104}, {206, 140}, {74, 122}}; for (int i = 0; i < 4 + p.legoN * 2; i++) prop(i % 4, at[i][0], at[i][1]); flash(L("לגרור את הלגו לקופסה!", "Drag the bricks to the box!"), 2600); }

  // ---- Falling off the board, a shark or a crater: an ambulance, and the player is the doctor.
  uint8_t heals = 0;
  void rescue() {
    static const uint8_t what[][3] = {{3, 5, 4}, {5, 2, 0}, {0, 1, 2}}; // beach: bite, air, cut. moon: air, bump, leg. skate: leg, scrape, bump
    const uint8_t *w = what[game.type - BEACH]; int i = (int)(rnd() * 3) % 3; p.ward[0] = w[i]; p.ward[1] = w[(i + 1 + (rnd() < .5f)) % 3]; ailing = rnd() < .5f ? 2 : 1;
    p.health = fmaxf(fminf(p.health, 30), p.health - 10); p.cured = 0; p.wardFor = 0; dirtySave = true; play(AMBULANCE, 3800); flash(L("ניגו ניגו! האמבולנס בדרך!", "Nee-naw! The ambulance is coming!"), 3800);
  }
  uint8_t ailing = 0;
  void discharge() { p.wardN = 0; p.cured = 0; p.bandage = 2 * H; p.health = clamp(p.health + 15); propN = 0; roamAt = now; dirtySave = true; flash(L("חזרנו הביתה.", "We're back home."), 3000); }
  void wound(int which, float &x, float &y) const { static const float at[6][2] = {{.42f, .95f}, {-.42f, .9f}, {.1f, -.78f}, {-.8f, .15f}, {.55f, -.45f}, {0, .32f}}; x = midX + at[which][0] * size; y = midY + at[which][1] * size; }
  // What the doctor has put on so far, and the plaster it goes home with.
  void dressings() {
    int m = p.wardN || anim == TREAT || anim == CURE ? p.cured : 0; if (p.bandage > 0 && !p.wardN) m |= 16;
    for (int i = 0; i < 6; i++) if (m & 1 << i) {
      float fx_, fy_; wound(i, fx_, fy_); int x = lroundf(fx_), y = lroundf(fy_);
      if (i == 0) { px(x - 6, y - 5, 13, 9); px(x - 5, y - 4, 11, 7, WHITE); px(x - 2, y - 4, 1, 7, MID); px(x + 2, y - 4, 1, 7, MID); }
      if (i == 1) for (int j = 0; j < 5; j++) px(x - 4 + j * 2, y + (j % 2) * 2, 2, 2, BLUSH);
      if (i == 2) { px(x - 6, y - 4, 13, 7); px(x - 5, y - 3, 11, 5, PAL); px(x - 3, y - 2, 2, 1, WHITE); }
      if (i == 3) { px(x - 5, y, 11, 1); for (int j = 0; j < 4; j++) px(x - 4 + j * 3, y - 2, 1, 5); }
      if (i == 4) { px(x - 6, y - 3, 13, 6); px(x - 5, y - 2, 11, 4, SHADE); px(x - 2, y - 2, 5, 4, WHITE); }
      if (i == 5) { oval(x, y, 6, 4, INK); oval(x, y, 5, 3, WHITE); }
    }
  }

  // ---- Getting to know it: fifteen traits go by; right is yes, left is no, five in all.
  int traitAt = 0; uint16_t picked = 0;
  static int countBits(uint16_t v) { int n = 0; for (; v; v &= v - 1) n++; return n; }
  bool has(int t) const { return p.traits >> t & 1; }
  void judge(float dx) {
    if (fabsf(dx) < 34) return; if (dx > 0) picked |= 1 << traitAt;
    if (countBits(picked) >= 5) { settleTraits(); return; }
    do traitAt = (traitAt + 1) % TRAIT_COUNT; while (picked >> traitAt & 1);
  }
  void settleTraits() { while (countBits(picked) < 5) picked |= 1 << (int)(rnd() * TRAIT_COUNT) % TRAIT_COUNT; p.traits = picked; dirtySave = true; screen = HOME; play(HAPPY, 2200); flash(L("זה האופי שלי!", "That's just like me!"), 2200); }
  // One of its traits comments on what was just done, but not every time.
  void react(Sit s) { if (!p.traits || (s >= FED && rnd() < .5f)) return; reactAt = now + 2600; reactTo = s; }
  uint32_t reactAt = 0, chatAt = 0; Sit reactTo = IDLE_;
  const char *voice(Sit s, int slot) const { int n = slot % 5; for (int t = 0; t < TRAIT_COUNT; t++) if (has(t) && !n--) return L(TRAITS[t][s].he, TRAITS[t][s].en); return nullptr; }
  void chat() {
    if (reactAt && now >= reactAt && !msg && !busy()) { reactAt = 0; if (alive() && !p.asleep && !game.on && !scene()) flash(voice(reactTo, (int)(rnd() * 5)), 4000); }
    if (!alive() || p.asleep || game.on || scene() || hand || need() != IDLE || !p.traits || now - touched < 5000) { chatAt = now; return; }
    if (now - chatAt > 38000) { chatAt = now; flash(voice(p.place ? FUN : IDLE_, (int)(rnd() * 5)), 4500); }
  }
  // While a wish waits: plain words, then a trait or, when it is cross, a complaint.
  const char *grumble() const {
    int slot = (now - wishAt) / 20000; if (slot % 2 == 0) return nullptr; Need w = need(); if (w == DYING || w == SPENT || w == HURT || w == IDLE) return nullptr;
    int r = w == HUNGRY ? R_HUNGRY : w == BORED ? R_BORED : w == OUTING ? R_OUTING : w == TIRED ? R_TIRED : w == DIRTY ? R_DIRTY : w == MESSY ? R_MESSY : w == TOILET_NEED ? R_NEEDTOILET : w == SICK ? R_SICK : R_SAD;
    if (temper()) { const Line *l = RANTS[r][temper() - 1]; int n = 0; while (n < 3 && l[n].he) n++; const Line &x = l[slot / 2 % n]; return L(x.he, x.en); }
    return p.traits ? voice(w == SICK || w == SAD ? BAD : WAIT, slot / 2) : nullptr;
  }

  // ---- Drawing. A sticker has a thick outline, so it reads as a thing that can be picked up.
  void sticker(const char *const *a, int cx, int cy, int s, uint8_t c, uint8_t edge = INK) {
    int n = 0, w = strlen(a[0]); while (n < 11 && a[n]) n++; int x = cx - w * s / 2, y = cy - n * s / 2;
    for (int pass = 0; pass < 2; pass++) for (int j = 0; j < n; j++) for (int i = 0; i < w; i++) if (a[j][i] != '.') { if (!pass) dot(x + i * s - 3, y + j * s - 3, s + 6, s + 6, edge); else dot(x + i * s, y + j * s, s, s, a[j][i] == 'o' ? WHITE : a[j][i] == 'x' ? INK : a[j][i] == 'r' ? HEARTS : a[j][i] == 'g' ? MID : a[j][i] == 'y' ? GOLD : c); }
  }
  void ingredient(int dish, int which, int x, int y) {
    enum { BALL, TOMATO, WEDGE, PITA, TRIO, JAR, BOWL, FISH, SHEET, BAG, EGG_, DROP, CARROT, NOODLE, CUKE, BOTTLE };
    static const char *const art[][11] = {
      {"..#####..", ".##ooo##.", "##oo#####", "#########", "#########", ".#######.", nullptr}, {"...ggg...", "..##g##..", ".#o#####.", "#o#######", "#########", ".#######.", "..#####..", nullptr},
      {".......##", "....#####", "..#####x#", "#########", "##x######", "######x##", nullptr}, {"..#####..", ".#######.", "####x####", "#########", "xxxxxxxxx", nullptr},
      {"...###...", "..#####..", "...###...", ".##...##.", "####.####", ".##...##.", nullptr}, {".xxxxxxx.", ".xxxxxxx.", "..#####..", ".#######.", ".#ooooo#.", ".#######.", ".#######.", nullptr},
      {"..o.o.o..", ".ooooooo.", "ooooooooo", "#########", ".#######.", "..#####..", nullptr}, {"..####..#", ".######.#", "#x#######", "#########", ".######.#", "..####..#", nullptr},
      {"#########", "#g#g#g#g#", "#########", "#g#g#g#g#", "#########", "#g#g#g#g#", nullptr}, {".oo.o.oo.", "..ooooo..", ".#######.", ".##yyy##.", ".##yyy##.", ".#######.", ".#######.", nullptr},
      {"...###...", "..#####..", ".#######.", ".##yyy##.", ".##yyy##.", "..#####..", nullptr}, {"....#....", "...###...", "..#####..", ".##o####.", ".#o#####.", ".#######.", "..#####..", nullptr},
      {".gg.g.gg.", "..ggggg..", "..#####..", "..####x..", "...###...", "...#x#...", "....#....", nullptr}, {"#..#..#..", ".#..#..#.", "..#..#..#", ".#..#..#.", "#..#..#..", ".#..#..#.", nullptr},
      {"..####...", ".##o####.", "##o##o###", "###o##o##", ".####o##.", "...####..", nullptr}, {"...xxx...", "...###...", "...###...", "..#####..", "..#ooo#..", "..#ooo#..", "..#####..", nullptr}};
    static const uint8_t is[6][3][2] = {{{BALL, BLUSH}, {TOMATO, HEARTS}, {WEDGE, GOLD}}, {{PITA, SHADE}, {TRIO, BROWN}, {JAR, WHITE}}, {{BOWL, PAL}, {FISH, BLUSH}, {SHEET, INK}}, {{BAG, PAL}, {EGG_, WHITE}, {JAR, BROWN}}, {{DROP, PAL}, {CARROT, SHADE}, {NOODLE, GOLD}}, {{TOMATO, HEARTS}, {CUKE, MID}, {BOTTLE, GOLD}}};
    const uint8_t *w = is[dish][which]; sticker(art[w[0]], x, y, 4, w[1]);
  }
  void tool(int which, int x, int y) {
    static const char *const art[][11] = {{"ooggoggoo", "ooggoggoo", "ooggoggoo", "ooggoggoo", "ooggoggoo", nullptr}, {"..xx.....", "..xxx....", ".#####...", ".#ooo#...", ".#oro#...", ".#ooo#...", ".#####...", nullptr},
      {".#######.", "#oo###o##", "##o#####o", "###o##o##", "#o#######", ".#######.", nullptr}, {"xx......r", "xx.....r.", "..x...r..", "...x.r...", "....x....", "...r.x...", "..r...xx.", nullptr},
      {".#######.", "###ooo###", "#x#ooo#x#", "###ooo###", ".#######.", nullptr}, {"..ooooo..", ".oo###oo.", ".o#####o.", ".oo###oo.", "..ooooo..", "....x....", "...xx....", nullptr}};
    static const uint8_t c[] = {WHITE, PAL, PAL, INK, SHADE, PAL}; sticker(art[which], x, y, 4, c[which], which == 3 ? WHITE : INK);
  }
  void handles() { // where the glass can be pulled from
    dot(100, 228, 41, 5, TEXT); dot(103, 226, 35, 1, TEXT); if (!talking()) dot(106, 8, 29, 4, TEXT);
    int breathe = (now / 700) % 2 * 2; for (int i = 0; i < 4; i++) { dot(5 + i * 2 + breathe, 120 - i * 3, 3, 1 + i * 6, TEXT); dot(232 - i * 2 - breathe, 120 - i * 3, 3, 1 + i * 6, TEXT); }
  }
  void kitchen(int f) {
    box(3, 9, 13, 29); px(3, 19, 13, 1, MID); px(13, 13, 1, 4, INK); px(13, 22, 1, 5, INK); px(6, 12, 2, 2, HEARTS); box(19, 5, 20, 9); px(29, 5, 1, 9, MID);
    px(18, 25, 44, 2, BROWN); box(19, 27, 22, 11); px(30, 27, 1, 10, MID); box(41, 27, 20, 11); px(44, 30, 14, 6, INK); px(45, 31, 12, 4, SHADE);
    px(46, 19, 10, 6, INK); px(44, 20, 14, 2, INK); px(47, 20, 8, 1, HEARTS); for (int i = 0; i < 3; i++) { float u = fmodf(now / 900.f + i / 3.f, 1); px(48 + i * 3 + sinf(u * 6), 16 - u * 9, 1, 2, WHITE); } px(-8, f, 80, 1, MID);
  }
  void toilet(int x, int y) { // the seat's middle, in cells
    px(x + 6, y - 16, 9, 18); px(x + 7, y - 15, 7, 16, WHITE); px(x + 5, y - 17, 11, 2); px(x - 10, y, 22, 2); px(x - 8, y + 2, 18, 3); px(x - 7, y + 2, 16, 2, WHITE); px(x - 5, y + 5, 12, 4); px(x - 4, y + 4, 10, 4, WHITE);
  }
  void bricksAt(int x, int f) { static const uint8_t b[][3] = {{0, 0, 1}, {4, 0, 2}, {2, 1, 3}, {2, 2, 4}}; for (auto &q : b) brick(ox + (x + q[0]) * k, oy + (f - 4 - q[1] * 4) * k, 4 * k, q[2]); }

  void drawCards() {
    uint8_t o[12]; int n = cards(o), base = floorf(cardPos); float part = cardPos - base;
    for (int q = 0; q < 2; q++) {
      int at = lroundf((q - part) * 240), c = o[((base + q) % n + n) % n]; clipL = at < 0 ? 0 : at; clipR = at + 240 > 240 ? 240 : at + 240; if (clipL >= clipR) continue;
      k = 3; ox = 24 + at; oy = 66; const int f = 38; Look me = self(); me.stage = p.stage == BABY ? BABY : CHILD; me.crown = false; me.happy = true; me.sick = me.asleep = false; int x = 28, ground = f; bool show = true;
      if (c >= MEAL) { const Dish &d = DISHES[c - MEAL]; oval(32, 26, 26, 6, INK); oval(32, 25, 25, 5, WHITE); sticker(d.art, 120 + at, 112, 7, SHADE); show = false; }
      else if (c == KITCHEN) { kitchen(f); x = 30; }
      else if (c == LUNCH) { px(-8, f, 80, 1, MID); dish(168 + at, 158, 0, 5, p.dish); }
      else if (c == TOYBOX) { living(f); bricksAt(46, f); x = 24; } else if (c == BATHROOM) { bath(f); toilet(46, 29); px(-8, f, 80, 1, MID); x = 20; }
      else if (c == BEDROOM) { bedroom(false); px(-8, f, 80, 1, MID); show = false; Look l = me; l.asleep = true; body(36, 30, l, now); }
      else if (c == CABINET) { px(-8, f, 80, 1, MID); box(36, 6, 24, 20); px(46, 9, 4, 14, HEARTS); px(41, 14, 14, 4, HEARTS); syringe(36, 32, 0); x = 18; me.sick = true; me.happy = false; }
      else if (c == OUTSIDE) { scenery(PARK, f); px(4, 8, 2, 30, BROWN); px(4, 8, 20, 2, BROWN); px(22, 8, 2, 30, BROWN); x = 34; }
      else if (deck == GAMES) { px(-8, f, 80, 1, MID); if (c == ROCKS) { cactus(50, f); ground = f - 9; } else { bricksAt(46, f); if (c == LEGO_BOX) toyBox(ox + 13 * 3, oy + (f - 12) * 3); else bricksAt(4, f); x = c == LEGO_BOX ? 36 : 28; } }
      else if (c == INDOORS) { living(f); px(-8, f, 80, 1, MID); }
      else { if (c == MOON) dot(0, 0, 240, 240, INK); scenery(c, f); if (c == SKATE) { ledge(x, ground, false); ground -= 4; } if (c == MOON) bubble(x, ground, me.stage == BABY ? 9 : 12); }
      if (show) body(x, ground, me, now); label(cardName(c), 120 + at, 26, 3, TEXT);
    }
    clipL = 0; clipR = 240;
    if (deck == MEALS && !p.dishAsked) label(L("מה אני הכי אוהב?", "My favourite food?"), 120, 54, 2, TEXT);
    for (int i = 0; i < 4; i++) { dot(5 + i * 2, 120 - i * 3, 3, 1 + i * 6, TEXT); dot(232 - i * 2, 120 - i * 3, 3, 1 + i * 6, TEXT); }
    int here = ((int)lroundf(cardPos) % n + n) % n; for (int i = 0; i < n; i++) disc(120 + lroundf((i - (n - 1) / 2.f) * 13), 212, i == here ? 5 : 3, i == here ? TEXT : MID);
  }
  void toyBox(int x, int y) { dot(x - 36, y - 6, 72, 42, INK); dot(x - 33, y - 3, 66, 36, HEARTS); dot(x - 40, y - 10, 80, 9, INK); dot(x - 9, y + 8, 18, 9, GOLD); }

  void drawStatus() {
    const char *names[] = {L("שובע", "Food"), L("שמחה", "Fun"), L("אנרגיה", "Energy"), L("בריאות", "Health")}; float v[] = {p.food, p.fun, p.energy, p.health};
    label(L("טמלולי", "Tamalulli"), 120, 26, 3, TEXT);
    for (int i = 0; i < 4; i++) {
      int y = 66 + i * 25, bx = english ? 122 : 38; uint16_t t[12]; int c = decode(names[i], t, 12); line(t, c, english ? 42 + measure(t, c) * 2 : 200, y, 2, INK);
      dot(bx, y + 3, 80, 16, INK); dot(bx + 3, y + 6, 74, 10, WHITE); int w = lroundf(v[i] * .74f); if (v[i] >= 25 || (now / 400) % 2) dot(english ? bx + 3 : bx + 77 - w, y + 6, w, 10, v[i] < 25 ? HEARTS : i == 0 ? SHADE : i == 1 ? BLUSH : i == 2 ? GOLD : MID);
    }
    char s[60]; int d = p.age / 86400; if (d) snprintf(s, sizeof s, L("ימים ביחד: %d", "Days together: %d"), d); else snprintf(s, sizeof s, L("שעות ביחד: %d", "Hours together: %d"), (int)(p.age / H)); label(s, 120, 172, 2, INK);
    heart(38, 65, HEARTS);
  }
  void drawTraiting() {
    float dx = held ? fx - startX : 0; int yes = dx > 34, no = dx < -34; k = 3; ox = oy = 0; bigBody(p.kind, now);
    label(L("איזה אופי יש לי?", "What am I like?"), 120, 20, 2, TEXT); label(L(TRAITS[traitAt][NAME_].he, TRAITS[traitAt][NAME_].en), 120 + lroundf(dx * .5f), 42, 3, TEXT);
    label(L("לא", "No"), 34, 108, 3, no ? HEARTS : TEXT); label(L("כן", "Yes"), 205, 108, 3, yes ? HEARTS : TEXT); for (int i = 0; i < 4; i++) { dot(8 + i * 2, 146 - i * 3, 3, 1 + i * 6, TEXT); dot(229 - i * 2, 146 - i * 3, 3, 1 + i * 6, TEXT); }
    label(L("לנער להפתעה", "Or shake me!"), 120, 188, 2, TEXT); for (int i = 0; i < 5; i++) { disc(94 + i * 13, 214, 5, TEXT); if (i >= countBits(picked)) disc(94 + i * 13, 214, 3, BG); }
  }
  void drawScene() {
    k = 3; ox = oy = 0; Look me = self(); me.stage = p.stage == BABY ? BABY : CHILD; me.crown = false; me.asleep = false; me.temper = 0;
    if (screen == COOKING) {
      px(0, 66, 80, 14, MID); px(0, 66, 80, 1); int x = 40, y = 47; bool hot = put_ >= 3; if (hot) for (int i = 0; i < 9; i++) px(24 + i * 4, 64 - (int)(now / 110 + i) % 3 * 2, 2, 5 + (now / 90 + i) % 3, i % 2 ? HEARTS : GOLD);
      oval(x - 22, y + 4, 4, 3, INK); oval(x + 22, y + 4, 4, 3, INK); px(x - 20, y, 41, 14, INK); oval(x, y + 13, 20, 5, INK); px(x - 18, y, 37, 13, PAL); oval(x, y + 12, 18, 4, PAL); px(x - 16, y + 7, 2, 7, WHITE); oval(x, y, 21, 7, INK); oval(x, y, 19, 5, put_ ? SHADE : MID);
      float turn = stirred / 60; for (int i = 0; i < put_ * 2; i++) { float a = turn + i * 1.05f; oval(x + lroundf(cosf(a) * 12), y + lroundf(sinf(a) * 3), 2, 1, i % 3 == 0 ? HEARTS : i % 3 == 1 ? GOLD : WHITE); }
      if (hot) { int sx = held ? fx / 3 : x + 10, sy = held ? fy / 3 : y; if (sx < 24) sx = 24; if (sx > 56) sx = 56; if (sy > y + 3) sy = y + 3; if (sy < y - 3) sy = y - 3; for (int i = 0; i < 24; i++) px(sx + i * .4f, sy - i, 3, 1, BROWN); oval(sx, sy, 3, 1, BROWN); for (int i = 0; i < 4; i++) { float u = fmodf(now / 1200.f + i * .25f, 1); px(26 + i * 9 + sinf(u * 7) * 2, 38 - u * 18, 2, 2, WHITE); } for (int i = 0; i < 30; i++) if (i < stirred / 30) { float a = i * (float)M_PI / 15 - (float)M_PI / 2; disc(120 + lroundf(cosf(a) * 113), 120 + lroundf(sinf(a) * 113), 4, HEARTS); } }
      for (int i = 0; i < propN; i++) if (!props[i].used) ingredient(meal, props[i].kind, props[i].x, props[i].y);
      if (held_ >= 0) { const Line &l = PARTS[meal][props[held_].kind]; label(L(l.he, l.en), 120, 196, 3, TEXT); }
    } else if (screen == BATH) {
      oy = 26; for (int y = 0, r = 0; y < 48; y += 7, r++) { px(0, y, 80, 1, MID); for (int x = r % 2 * 6; x < 80; x += 12) px(x, y, 1, 7, MID); } oy = 0; px(0, 58, 80, 1); toilet(58, 45);
      const Prop &a = props[0], &s = props[1]; bool lifted = held_ == 0; body(lroundf(a.x / 3), lroundf(a.y / 3) + 11, me, now); if (!lifted) px(a.x / 3 - 7, 59, 15, 1, MID); sponge(s.x, s.y);
    } else if (screen == BEDSIDE) {
      px(0, 58, 80, 1); px(39, 22, 18, 14); px(40, 23, 16, 12, INK); oval(48, 28, 3, 3, GOLD); px(42, 31, 1, 1, WHITE); px(53, 25, 1, 1, WHITE);
      px(32, 48, 42, 7); px(33, 49, 40, 5, WHITE); px(33, 51, 26, 4, PAL); px(33, 55, 3, 3); px(70, 55, 3, 3); px(73, 34, 3, 24, BROWN); px(62, 44, 10, 5); px(63, 45, 8, 3, WHITE); const Prop &a = props[0]; body(lroundf(a.x / 3), lroundf(a.y / 3) + 11, me, now);
    } else if (screen == TIDYING) {
      px(0, 52, 80, 28, MID); toyBox(120, 176); for (int i = 0; i < propN; i++) if (!props[i].used) { int s = i == held_ ? 30 : 25; brick(props[i].x - s / 2, props[i].y - s / 2, s, props[i].kind + 1); }
    }
    dot(100, 230, 41, 4, TEXT); if (msg) say(msg, TEXT);
  }
  void sponge(int x, int y) { static const char *const a[] = {".########.", "##o####o##", "####o#####", "#o####o###", "##########", ".########.", nullptr}; sticker(a, x, y, 4, GOLD); }
  void drawWard() {
    k = 3; ox = oy = 0; px(0, 26, 80, 1, MID); px(6, 30, 12, 12, WHITE); px(11, 32, 2, 8, HEARTS); px(8, 35, 8, 2, HEARTS); px(66, 22, 1, 40); px(63, 24, 7, 9); px(64, 25, 5, 7, PAL); // sign and drip
    bigBody(p.kind, now); dressings(); float x, y; wound(p.ward[0], x, y);
    if (!anim) { if ((now / 300) % 2) for (int i = 0; i < 12; i++) { float a = i * (float)M_PI / 6; px(x + cosf(a) * 8 - 1, y + sinf(a) * 8 - 1, 2, 2, HEARTS); } spark(x, y, true); }
    if (anim == CURE) { for (int i = 0; i < 6; i++) { float a = now / 200.f + i; spark(x + cosf(a) * 9, y + sinf(a) * 9, i % 2); } }
    if (anim == TREAT) for (int i = 0; i < 4; i++) { float u = fmodf(now / 1300.f + i * .25f, 1); heart(10 + i * 18, 60 - u * 44, HEARTS); }
    if (anim != TREAT) for (int i = 0; i < propN; i++) if (i != held_) tool(props[i].kind, props[i].x, props[i].y); if (held_ >= 0) tool(props[held_].kind, props[held_].x, props[held_].y);
    static const Line hurt[] = {{"נשברה לי הרגל!", "I broke my leg!"}, {"השתפשפה לי הברך!", "I scraped my knee!"}, {"יש לי מכה בראש!", "I bumped my head!"}, {"הכריש נשך אותי!", "The shark bit me!"}, {"יש לי שריטה!", "I have a scratch!"}, {"קשה לי לנשום!", "I can't breathe well!"}};
    static const Line names[] = {{"גבס", "Cast"}, {"חיטוי", "Disinfect"}, {"קרח", "Ice"}, {"תפרים", "Stitches"}, {"פלסטר", "Plaster"}, {"חמצן", "Oxygen"}};
    if (msg) say(msg, TEXT); else if (held_ >= 0) label(L(names[props[held_].kind].he, names[props[held_].kind].en), 120, 30, 3, TEXT); else say(L(hurt[p.ward[0]].he, hurt[p.ward[0]].en), TEXT);
  }
  void drawAmbulance() {
    k = 3; ox = oy = 0; float s = (now - animAt) / 1000.f; const int f = 60; px(0, f, 80, 20, MID); px(0, f, 80, 1); for (int i = 0; i < 6; i++) px(i * 15, f + 8, 7, 1, WHITE);
    int x = lroundf(s < 2.2f ? 84 - 52 * ease(s / 1.2f) : 32 - 90 * ease((s - 2.2f) / 1.4f)); Look me = self(); me.sick = true; me.happy = false; me.stage = p.stage == BABY ? BABY : CHILD; me.crown = false; if (s < 2) body(lroundf(18 + 30 * ease((s - 1.3f) / .7f)), f, me, now);
    bool on = (now / 140) % 2; px(x + 11, f - 28, 32, 25); px(x + 12, f - 27, 30, 23, WHITE); px(x, f - 18, 13, 15); px(x + 1, f - 17, 12, 13, WHITE); px(x + 2, f - 16, 7, 6, PAL); px(x + 25, f - 23, 4, 13, HEARTS); px(x + 20, f - 19, 14, 4, HEARTS); px(x, f - 7, 43, 2, HEARTS);
    for (int i = 0; i < 2; i++) { int w = x + (i ? 34 : 8); oval(w, f - 3, 5, 5, INK); oval(w, f - 3, 2, 2, WHITE); } px(x + 16, f - 32, 8, 4, on ? HEARTS : PAL); if (on) { px(x + 11, f - 35, 3, 2, HEARTS); px(x + 26, f - 35, 3, 2, HEARTS); px(x + 19, f - 37, 2, 3, HEARTS); }
    if (msg) say(msg, TEXT);
  }
