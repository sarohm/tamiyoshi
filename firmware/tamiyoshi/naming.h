// Its name, spelled with a wheel of letters around the rim. This file is part of the class in pet.h, which includes it in its body.
// The wheel turns with the finger; a touch on the pet adds the letter at the top, a swipe aside erases, a swipe up is done.

  static constexpr int LONGEST = 8;
  uint8_t spelled[LONGEST] = {}, spelledN = 0; float wheel = 0, wheelTo = 0, grab = 0; bool onWheel = false;
  const char *called() const { return p.name[0] ? p.name : L("טמלולי", "Tamalulli"); }
  int letters() const { return english ? 26 : 22; }
  // Letter i of the wheel. Hebrew letters that change at the end of a word do so by themselves.
  uint16_t letter(int i, bool first, bool last) const {
    if (english) return (first ? 'A' : 'a') + i;
    static const uint16_t he[] = {0x5D0, 0x5D1, 0x5D2, 0x5D3, 0x5D4, 0x5D5, 0x5D6, 0x5D7, 0x5D8, 0x5D9, 0x5DB, 0x5DC, 0x5DE, 0x5E0, 0x5E1, 0x5E2, 0x5E4, 0x5E6, 0x5E7, 0x5E8, 0x5E9, 0x5EA};
    uint16_t c = he[i]; return last && !first && (c == 0x5DB || c == 0x5DE || c == 0x5E0 || c == 0x5E4 || c == 0x5E6) ? c - 1 : c;
  }
  int atTop() const { int n = letters(); return ((int)lroundf(wheel) % n + n) % n; }
  void openNaming() { enter(NAMING); spelledN = 0; onWheel = false; wheel = wheelTo = 0; }
  // The letters stand a little apart from the big one at the top.
  static constexpr float GAP = .08f;
  float between() const { return ((float)M_PI - GAP) * 2 / letters(); }
  float angle() const { return atan2f(fy - 120, fx - 120); }
  void nameTouch(int phase) {
    float step = between();
    if (phase == 0) { onWheel = hyp(fx - 120, fy - 120) > 76; grab = angle(); return; }
    if (onWheel) {
      float a = angle(), turn = a - grab; if (turn > (float)M_PI) turn -= 2 * (float)M_PI; if (turn < -(float)M_PI) turn += 2 * (float)M_PI;
      if (phase == 1) { if (far > 14 && hyp(fx - 120, fy - 120) > 30) wheel -= turn / step; grab = a; return; }
      onWheel = false; wheelTo = lroundf(wheel); if (far > 14) return;
      float off = a + (float)M_PI / 2; if (off > (float)M_PI) off -= 2 * (float)M_PI; wheelTo += fabsf(off) < GAP + step / 2 ? 0 : lroundf((off > 0 ? off - GAP : off + GAP) / step); return; // a touch on a letter brings it to the top
    }
    if (phase != 2) return;
    float dx = fx - startX, dy = fy - startY;
    if (far <= 14) { if (fabsf(wheel - wheelTo) > .5f) { wheel = wheelTo; } if (spelledN < LONGEST) { spelled[spelledN++] = atTop(); sense(NOSE, 250); } }
    else if (fabsf(dx) > 30 && fabsf(dx) > fabsf(dy)) { if (spelledN) spelledN--; }
    else if (dy < -30) named();
  }
  void turnWheel(float dt) { if (!(held && onWheel)) wheel += (wheelTo - wheel) * fminf(1, dt * 14); }
  void spell(char *out) const {
    int n = 0; for (int i = 0; i < spelledN; i++) { uint16_t c = letter(spelled[i], !i, i == spelledN - 1); if (c < 128) out[n++] = c; else { out[n++] = 0xC0 | c >> 6; out[n++] = 0x80 | (c & 63); } } out[n] = 0;
  }
  void named() {
    bool before = p.name[0]; if (spelledN) spell(p.name); else if (!before) strcpy(p.name, L("טמלולי", "Tamalulli")); // no letters: it keeps the name it has
    dirtySave = true; screen = HOME; roamAt = now; play(HAPPY, 2400); snprintf(buf, sizeof buf, L("היי! אני %s!", "Hi! I'm %s!"), p.name); flash(buf, 2800);
    if (!p.found && !p.tried) afterwards(L("נחש מה אני אוהב לאכול!", "Guess what I love to eat!"), 2800);
  }
  void drawNaming() {
    k = 3; ox = oy = 0; bigBody(p.kind, now); int n = letters(); float step = between(); int top = atTop();
    for (int i = 0; i < n; i++) if (i != top) { float d = fmodf(i - wheel, n); if (d > n / 2.f) d -= n; if (d < -n / 2.f) d += n; float a = d * step + (d > 0 ? GAP : -GAP) - (float)M_PI / 2; uint16_t c = letter(i, true, false); const Glyph *g = glyph(c); if (g) put(c, 120 + lroundf(cosf(a) * 106) - wide(g), 120 + lroundf(sinf(a) * 106) - 11, 2, TEXT); }
    uint16_t c = letter(top, !spelledN, false); disc(120, 21, 20, INK); disc(120, 21, 17, HEARTS); if (const Glyph *g = glyph(c)) put(c, 120 - wide(g) * 3 / 2, 5, 3, WHITE);
    char s[20]; spell(s); if (spelledN) label(s, 120, 56, 3, TEXT); else label(L("איך קוראים לי?", "My name?"), 120, 58, 2, TEXT);
    const char *how[] = {L("נגיעה: עוד", "Touch: add"), L("הצידה: מחק", "Aside: erase"), L("למעלה: סוף", "Up: done")}; label(how[spelledN ? now / 2200 % 3 : 0], 120, 181, 2, TEXT);
  }
