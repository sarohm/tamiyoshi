// Tamiyoshi on the Waveshare ESP32-S3-Touch-LCD-1.28: a GC9A01 round screen, a CST816S touch
// panel and a QMI8658 motion sensor. Board: "Waveshare ESP32S3 Touch LCD 128". No libraries needed.
#include <Preferences.h>
#include <SPI.h>
#include <Wire.h>
#include "pet.h"

static const int TOUCH = 0x15;
static int motion = 0; // I2C address of the motion sensor, 0 if it did not answer
static const SPISettings LCD(40000000, MSBFIRST, SPI_MODE0);
static Tamiyoshi pet;
static Preferences store;
static uint16_t strip[240 * 16];
static uint32_t lastTouch = 0, lastSave = 0, callAt = 0;
static float leanNow[2];
static volatile bool touchEvent = false;
// The USB socket is wired to a serial chip on some revisions and straight to the ESP32 on others.
#define LOG(...) do { Serial.printf(__VA_ARGS__); Serial0.printf(__VA_ARGS__); } while (0)
static void IRAM_ATTR onTouch() { touchEvent = true; }

static void send(uint8_t cmd, const uint8_t *data, int n) {
  digitalWrite(SS, LOW);
  digitalWrite(LCD_DC, LOW); SPI.write(cmd);
  digitalWrite(LCD_DC, HIGH); if (n) SPI.writeBytes(data, n);
  digitalWrite(SS, HIGH);
}
// The maker's start-up sequence: command, number of data bytes, data.
static const uint8_t INIT[] = {
  0xEF,0, 0xEB,1,0x14, 0xFE,0, 0xEF,0, 0xEB,1,0x14, 0x84,1,0x40, 0x85,1,0xFF, 0x86,1,0xFF, 0x87,1,0xFF, 0x88,1,0x0A,
  0x89,1,0x21, 0x8A,1,0x00, 0x8B,1,0x80, 0x8C,1,0x01, 0x8D,1,0x01, 0x8E,1,0xFF, 0x8F,1,0xFF, 0xB6,2,0x00,0x20,
  0x36,1,0x08, 0x3A,1,0x05, 0x90,4,0x08,0x08,0x08,0x08, 0xBD,1,0x06, 0xBC,1,0x00, 0xFF,3,0x60,0x01,0x04,
  0xC3,1,0x13, 0xC4,1,0x13, 0xC9,1,0x22, 0xBE,1,0x11, 0xE1,2,0x10,0x0E, 0xDF,3,0x21,0x0C,0x02,
  0xF0,6,0x45,0x09,0x08,0x08,0x26,0x2A, 0xF1,6,0x43,0x70,0x72,0x36,0x37,0x6F,
  0xF2,6,0x45,0x09,0x08,0x08,0x26,0x2A, 0xF3,6,0x43,0x70,0x72,0x36,0x37,0x6F,
  0xED,2,0x1B,0x0B, 0xAE,1,0x77, 0xCD,1,0x63, 0x70,9,0x07,0x07,0x04,0x0E,0x0F,0x09,0x07,0x08,0x03, 0xE8,1,0x34,
  0x62,12,0x18,0x0D,0x71,0xED,0x70,0x70,0x18,0x0F,0x71,0xEF,0x70,0x70,
  0x63,12,0x18,0x11,0x71,0xF1,0x70,0x70,0x18,0x13,0x71,0xF3,0x70,0x70,
  0x64,7,0x28,0x29,0xF1,0x01,0xF1,0x00,0x07, 0x66,10,0x3C,0x00,0xCD,0x67,0x45,0x45,0x10,0x00,0x00,0x00,
  0x67,10,0x00,0x3C,0x00,0x00,0x00,0x01,0x54,0x10,0x32,0x98, 0x74,7,0x10,0x85,0x80,0x00,0x00,0x4E,0x00,
  0x98,2,0x3E,0x07, 0x35,0, 0x21,0,
};

static void startScreen() {
  pinMode(SS, OUTPUT); pinMode(LCD_DC, OUTPUT); pinMode(LCD_RST, OUTPUT); digitalWrite(SS, HIGH);
  SPI.begin(SCK, -1, MOSI, -1); SPI.beginTransaction(LCD); // nothing else uses this bus
  digitalWrite(LCD_RST, HIGH); delay(20); digitalWrite(LCD_RST, LOW); delay(20); digitalWrite(LCD_RST, HIGH); delay(120);
  for (unsigned i = 0; i < sizeof INIT;) { send(INIT[i], INIT + i + 2, INIT[i + 1]); i += 2 + INIT[i + 1]; }
  send(0x11, nullptr, 0); delay(120); send(0x29, nullptr, 0); delay(20);
}

static void show() {
  uint16_t pal[COLOURS]; for (int i = 0; i < COLOURS; i++) { const uint8_t *c = pet.rgb[i]; uint16_t v = (c[0] & 0xF8) << 8 | (c[1] & 0xFC) << 3 | c[2] >> 3; pal[i] = v >> 8 | v << 8; }
  static const uint8_t all[] = {0, 0, 0, 239};
  send(0x2A, all, 4); send(0x2B, all, 4); send(0x2C, nullptr, 0);
  digitalWrite(SS, LOW);
  for (int y = 0; y < 240; y += 16) {
    const uint8_t *from = pet.fb + y * 240;
    for (int i = 0; i < 240 * 16; i++) strip[i] = pal[from[i]];
    SPI.writeBytes((uint8_t *)strip, sizeof strip);
  }
  digitalWrite(SS, HIGH);
}

static bool readRegs(int dev, int reg, uint8_t *out, int n) {
  Wire.beginTransmission(dev); Wire.write(reg); if (Wire.endTransmission(false)) return false;
  if (Wire.requestFrom(dev, n) != n) return false;
  for (int i = 0; i < n; i++) out[i] = Wire.read();
  return true;
}
static void writeReg(int dev, int reg, int v) { Wire.beginTransmission(dev); Wire.write(reg); Wire.write(v); Wire.endTransmission(); }

static void startSensors() {
  pinMode(TP_RST, OUTPUT); digitalWrite(TP_RST, LOW); delay(10); digitalWrite(TP_RST, HIGH); delay(60);
  Wire.begin(SDA, SCL, 400000); Wire.setTimeOut(20);
  writeReg(TOUCH, 0xFE, 1); // stay awake
  pinMode(TP_INT, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(TP_INT), onTouch, FALLING);
  for (int a : {0x6B, 0x6A}) { uint8_t id; if (!motion && readRegs(a, 0, &id, 1) && id == 0x05) motion = a; }
  if (motion) { writeReg(motion, 0x60, 0xB0); delay(30); writeReg(motion, 0x02, 0x40); writeReg(motion, 0x03, 0x25); writeReg(motion, 0x08, 0x01); } // 8 g, 235 Hz, accelerometer only; without the reset it can repeat one frozen reading
}

static void readTouch(uint32_t now) {
  static bool down = false; static uint32_t seen = 0; static int x = 0, y = 0;
  if (!touchEvent && !down) return;
  touchEvent = false;
  uint8_t r[5];
  if (readRegs(TOUCH, 0x02, r, 5) && (r[0] & 15) == 1) {
    seen = lastTouch = now; x = (r[1] & 15) << 8 | r[2]; y = (r[3] & 15) << 8 | r[4];
    if (!down) LOG("touch %d,%d\n", x, y);
    down = true;
  } else if (now - seen > 60) { if (down) LOG("lift %d,%d feel %d\n", x, y, pet.feels()); down = false; }
  pet.touch(down, x, y);
}
static void readMotion(uint32_t now) {
  static uint32_t at = 0, firstJolt = 0; static int jolts = 0; static float was[3];
  if (!motion || now - at < 40) return; at = now;
  uint8_t r[6]; if (!readRegs(motion, 0x35, r, 6)) return;
  float d = 0, g[3]; for (int i = 0; i < 3; i++) { float v = (int16_t)(r[i * 2] | r[i * 2 + 1] << 8) / 4096.f; g[i] = v; d += fabsf(v - was[i]); was[i] = v; }
  leanNow[0] += (g[1] - leanNow[0]) * .15f; leanNow[1] += (-g[0] - leanNow[1]) * .15f; // the sensor's x points at the USB socket
  pet.lean(constrain(leanNow[0], -1.f, 1.f), constrain(leanNow[1], -1.f, 1.f));
  if (now - firstJolt > 700) jolts = 0;
  if (d > 1.6f) { if (!jolts++) firstJolt = now; if (jolts >= 4) { jolts = 0; lastTouch = now; pet.shaken(); } }
}

void setup() {
  Serial.begin(115200); Serial0.begin(115200);
  pinMode(LCD_BACKLIGHT, OUTPUT); digitalWrite(LCD_BACKLIGHT, LOW);
  startScreen(); startSensors();
  pet.rnd32 = esp_random;
  store.begin("tamiyoshi"); Pet saved = {}; bool ok = store.getBytesLength("pet") >= OLD_SAVE && store.getBytes("pet", &saved, sizeof saved) >= OLD_SAVE;
  pet.begin(ok ? &saved : nullptr, millis());
  pet.frame(millis()); show(); analogWrite(LCD_BACKLIGHT, 255); lastTouch = millis();
  LOG("Tamalulli: %s, motion sensor %s\n", ok ? "pet loaded" : "new pet", motion ? "found" : "missing");
}

void loop() {
  static bool called = false; static int light = 255; static uint32_t frames = 0, report = 0;
  uint32_t now = millis();
  readTouch(now); readMotion(now);
  pet.frame(now); show(); frames++;
  // The board has no speaker: a new wish lights the screen up and pulses it, and again every three minutes.
  bool calls = pet.calling();
  if (calls && (!called || now - callAt > 180000)) { callAt = now; } called = calls;
  bool pulsing = calls && now - callAt < 4000;
  int want = pulsing ? (now / 250 % 2 ? 255 : 90) : pet.playing() || now - lastTouch < 60000 ? 255 : pet.p.asleep ? 12 : 60;
  if (want != light) analogWrite(LCD_BACKLIGHT, light = want);
  if ((pet.dirtySave && now - lastSave > 2000) || now - lastSave > 60000) { pet.dirtySave = false; lastSave = now; store.putBytes("pet", &pet.p, sizeof pet.p); }
  if (now - report > 10000) { LOG("lean %.1f,%.1f %.1f fps, stage %d, food %.0f fun %.0f energy %.0f health %.0f\n", leanNow[0], leanNow[1], frames * 1000.f / (now - report), pet.p.stage, pet.p.food, pet.p.fun, pet.p.energy, pet.p.health); report = now; frames = 0; }
  uint32_t spent = millis() - now; if (spent < 33) delay(33 - spent);
}
