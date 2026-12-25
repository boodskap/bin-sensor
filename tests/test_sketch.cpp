// Runs the sketch itself against a pretend bin, lid, distance sensor and radio: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <vector>

#include "bin_sensor.ino"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

uint32_t fakeMs = 0;
uint16_t fakeBatteryMv = 4000;
uint32_t batteryReads = 0;
std::map<uint8_t, int32_t> fakeSettings;
TwoWire Wire;

// ---------- The bin ----------

static bool lidShut = true;
static uint32_t rattleUntil = 0;                      // the ball jumps about after a slam
static float below[4] = {600, 600, 600, 600};         // mm under each quarter of the view
static float roomMm = 1250;                           // what it would see with the lid open
static bool connected = true, silent = false, noEcho = false;
static uint32_t looks = 0, looksWithLidOpen = 0;
static int shortedWire = -1;

static void fill(float mm) { for (float& b : below) b = mm; }

bool VL53L1X::init() {
  CHECK(Wire.on && Wire.data == D7 && Wire.clock == D6);
  looks++;
  if (!lidShut) looksWithLidOpen++;
  return connected;
}
uint16_t VL53L1X::readSingle() {
  delay(55);
  if (silent) { timedOut_ = true; return 0; }
  int zone = -1;
  const uint8_t centres[4] = {163, 227, 92, 28};
  for (int i = 0; i < 4; i++) if (centres[i] == centre_) zone = i;
  CHECK(zone >= 0);
  const float mm = lidShut ? below[zone] : roomMm;
  ranging_data.range_status = noEcho || mm > 1300 ? SignalFail : RangeValid;
  if (std::rand() % 20 == 0) ranging_data.range_status = SigmaFail;  // now and then a bad one
  ranging_data.range_mm = mm + std::rand() % 11 - 5;
  return ranging_data.range_mm;
}

// ---------- Pins ----------

static uint8_t modes[8];
void pinMode(uint8_t pin, uint8_t mode) { modes[pin] = mode; }
void digitalWrite(uint8_t, uint8_t) {}
int digitalRead(uint8_t pin) {
  if (pin != D0) return pin == shortedWire ? LOW : HIGH;
  CHECK(modes[D0] == INPUT_PULLUP);
  if (fakeMs < rattleUntil) return std::rand() % 2;
  return lidShut == TILT_CONNECTS_WHEN_SHUT ? LOW : HIGH;
}

// ---------- The radio ----------

struct Told { int level, full, distance, leftOpen, fault; uint32_t at; };
static std::vector<Told> heard;
static bool listening = true;
static uint32_t roundAt = 0;

static void round() {
  sensorlink::Report r;
  measure(r, 25);
  using namespace sensorlink;
  if (listening) heard.push_back({r.values.get(kLevel, -1), r.values.get(kFull, -1), r.values.get(kDistance, -1), r.values.get(kLeftOpen, -1), r.values.get(kSensorFault, -1), fakeMs});
  reported(listening);
  roundAt = millis();
}
static void minutes(float m) {
  const uint32_t start = fakeMs, length = m * 60000;
  while (fakeMs - start < length) {
    if ((reportNow() && millis() - roundAt >= 5000) || millis() - roundAt >= 7200000) round();
    CHECK(modes[D0] == INPUT_PULLDOWN);
    delay(SLEEP_STEP_MS);
  }
}
// Opens the lid, throws something in, and lets it slam
static void throwIn(float mm, float openMinutes = 0.2f) {
  lidShut = false;
  rattleUntil = fakeMs + 1500;
  minutes(openMinutes);
  fill(mm);
  lidShut = true;
  rattleUntil = fakeMs + 2000;
  minutes(1);
}
static bool near(int a, int b, int by) { return std::abs(a - b) <= by; }

int main() {
  setup();
  round();
  CHECK(heard.size() == 1 && heard[0].level == -1 && heard[0].distance == -1 && heard[0].fault == 0);

  // First look, 20 seconds after it finds the lid shut
  minutes(1);
  CHECK(heard.size() == 2 && near(heard[1].level, 0, 20) && near(heard[1].distance, 600, 10));
  CHECK(heard[1].full == 0 && heard[1].fault == 0);

  // A quiet day: one look an hour, a report every two hours, and the battery is left in peace
  heard.clear(); looks = 0; batteryReads = 0;
  minutes(24 * 60);
  CHECK(heard.size() == 12 && looks >= 23 && looks <= 25 && batteryReads < 40);

  // It fills through the day: told each time it changed by a tenth or more
  heard.clear();
  throwIn(480);
  CHECK(heard.size() == 1 && near(heard[0].level, 250, 20));
  throwIn(470);
  CHECK(heard.size() == 1);  // too little to tell
  throwIn(360);
  CHECK(heard.size() == 2 && near(heard[1].level, 500, 20) && heard[1].full == 0);

  // Full: believed after a second look, three minutes later
  throwIn(170);
  CHECK(heard.back().full == 0 && near(heard.back().level, 896, 20));
  minutes(4);
  CHECK(heard.back().full == 1);
  // The heap sinks a little: still full, no going to and fro
  throwIn(210);
  minutes(70);
  CHECK(heard.back().full == 1 && watch.full());
  // Emptied
  throwIn(600);
  CHECK(heard.back().full == 0 && near(heard.back().level, 0, 20));

  // A bag that stands up for a moment and sinks: no warning
  heard.clear();
  throwIn(150);
  fill(300);
  minutes(10);
  for (const Told& t : heard) CHECK(t.full == 0);

  // A heap on one side only: the mean counts
  below[0] = 200; below[1] = below[2] = below[3] = 500;
  minutes(61);
  CHECK(near(watch.levelPermille(), 365, 20));

  // Never a look with the lid open, and slams never confuse it for long
  looksWithLidOpen = 0;
  for (int i = 0; i < 200; i++) throwIn(400, 0.05f + (std::rand() % 10) / 10.0f);
  CHECK(looksWithLidOpen == 0);
  CHECK(near(watch.levelPermille(), 416, 20) && !watch.fault() && !watch.leftOpen());

  // Left open: told after 15 minutes, once, and again when it is shut
  minutes(5);
  heard.clear();
  lidShut = false;
  minutes(14.5f);
  for (const Told& t : heard) CHECK(t.leftOpen == 0);
  minutes(2);
  CHECK(!heard.empty() && heard.back().leftOpen == 1);
  minutes(60 * 24 * 60.0f);  // forgotten for two months: past the point where the clock starts again
  CHECK(heard.back().leftOpen == 1);
  for (size_t i = 1; i < heard.size(); i++) if (heard[i - 1].leftOpen) CHECK(heard[i].leftOpen == 1);
  lidShut = true;
  minutes(1);
  CHECK(heard.back().leftOpen == 0);
  fakeSettings[sensorlink::kDoorDelayMin] = 0;  // never warn
  lidShut = false;
  minutes(120);
  CHECK(heard.back().leftOpen == 0);
  fakeSettings.clear();
  lidShut = true;
  minutes(2);

  // Mud on the window of a bin that was not full: a fault, the last level is kept, never "full"
  heard.clear();
  throwIn(450);
  const int before = heard.back().level;
  throwIn(10);
  minutes(5);
  CHECK(heard.back().fault == 1 && heard.back().full == 0 && heard.back().level == before);
  fill(450);  // wiped
  throwIn(450);
  CHECK(heard.back().fault == 0 && near(heard.back().level, 312, 20));
  // One splash that runs off at once is no fault
  heard.clear();
  throwIn(10);
  fill(450);
  minutes(5);
  for (const Told& t : heard) CHECK(t.fault == 0);
  // But waste may reach the window of a bin that was nearly full
  throwIn(200);
  throwIn(20);
  minutes(5);
  CHECK(heard.back().full == 1 && heard.back().level == 1000 && heard.back().fault == 0);
  throwIn(600);
  CHECK(heard.back().full == 0 && heard.back().level < 20);

  // The sensor's wires come loose: a fault within some ten minutes, and it recovers
  heard.clear();
  connected = false;
  throwIn(400);
  minutes(10);
  CHECK(heard.back().fault == 1);
  connected = true;
  throwIn(400);
  CHECK(heard.back().fault == 0 && near(heard.back().level, 416, 20));
  // It stops answering in the middle of a measurement
  silent = true;
  throwIn(400);
  minutes(10);
  CHECK(heard.back().fault == 1);
  silent = false;
  // A wire touches GND: the program must not hang
  throwIn(400);
  CHECK(heard.back().fault == 0);
  for (const int pin : {D6, D7}) {
    shortedWire = pin;
    const uint32_t looksBefore = looks;
    throwIn(400);
    minutes(10);
    CHECK(heard.back().fault == 1 && looks == looksBefore);
    shortedWire = -1;
    throwIn(400);
    CHECK(heard.back().fault == 0);
  }
  // No echo at all, as from a very deep or very black bin
  noEcho = true;
  minutes(130);
  CHECK(heard.back().fault == 1);
  noEcho = false;
  minutes(130);
  CHECK(heard.back().fault == 0);

  // Taught: the empty distance is copied from the reading, and shows in the very next report
  throwIn(520);
  fakeSettings[sensorlink::kEmptyMm] = heard.back().distance;
  round();
  CHECK(heard.back().level < 20);
  fakeSettings[sensorlink::kFullMm] = 700;  // makes no sense: no level, but no crash
  round();
  CHECK(heard.back().level == -1 && heard.back().full == 0);
  fakeSettings.clear();
  minutes(130);
  CHECK(near(heard.back().level, 166, 20));

  fakeSettings[sensorlink::kThreshold] = 10;  // a lower limit warns at once, a higher one stops it
  round();
  CHECK(heard.back().full == 1);
  fakeSettings.clear();
  round();
  CHECK(heard.back().full == 0);

  // Nobody listens: told later
  listening = false;
  throwIn(300);
  minutes(20);
  heard.clear();
  listening = true;
  minutes(1);
  CHECK(!heard.empty() && near(heard.back().level, 625, 20));

  // An empty battery: no looks and no reports of its own accord
  fakeBatteryMv = 3200;
  looks = 0;
  throwIn(170);
  minutes(30);
  CHECK(looks == 0);
  fakeBatteryMv = 4000;
  minutes(5);
  CHECK(heard.back().full == 1);

  // The clock starts again at 0 after 49.7 days
  throwIn(600);
  fakeMs = 0xFFFFFFFFu - 60000u;
  roundAt = fakeMs;
  rattleUntil = 0;
  heard.clear();
  lidShut = false;
  minutes(0.8f);
  fill(300);
  lidShut = true;
  minutes(2);
  CHECK(heard.size() >= 1 && near(heard.back().level, 625, 20));

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
