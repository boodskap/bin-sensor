// Works out how full the bin is from looks at the waste, and whether the lid was left open.
// Plain C++ without Arduino, so that it can be tested on a computer. Times are in milliseconds.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace bin {

constexpr uint32_t kSecond = 1000, kMinute = 60 * kSecond;
constexpr uint32_t kSettle = 20 * kSecond;        // after the lid shuts: hands are out and the waste lies still
constexpr uint32_t kConfirm = 3 * kMinute;        // before a warning is believed, it looks again
constexpr uint32_t kLookAnyway = 60 * kMinute;    // with the lid shut all the time
constexpr uint8_t kZones = 4;                     // the sensor looks at the four quarters of its view
constexpr uint8_t kZonesNeeded = 2;
constexpr uint16_t kCoveredMm = 40;               // nearer than the sensor can measure: something is on the window
constexpr int16_t kPlausiblePermille = 600;       // waste may reach the window from this level on
constexpr int16_t kHysteresisPermille = 100;      // "full" ends this far below the threshold
constexpr int16_t kNewsPermille = 100;            // tell at once when the level has changed this much
constexpr uint8_t kMissesForFault = 3;

struct Look {
  bool answered = false;          // the sensor's chip replied
  uint8_t seen = 0;               // zones with a usable echo
  uint16_t mm[kZones] = {};       // the first `seen` of these count
};

struct Limits {
  int32_t emptyMm, fullMm, thresholdPercent;
  uint32_t leftOpenMs;            // 0: never
};

// 0 to 1000, or -1 when the two distances make no sense
inline int16_t permille(uint16_t mm, const Limits& l) {
  if (l.emptyMm <= l.fullMm) return -1;
  const int32_t p = (l.emptyMm - mm) * 1000 / (l.emptyMm - l.fullMm);
  return p < 0 ? 0 : p > 1000 ? 1000 : p;
}

class Watch {
 public:
  // Call often. shut: the lid is shut, as the tilt switch says.
  void lid(bool shut, const Limits& l, uint32_t now) {
    if (!known_ || shut != shut_) {
      known_ = true;
      shut_ = shut;
      changedAt_ = now;
      longOpen_ = false;
      if (shut) plan(now, kSettle);
    }
    // Kept once it is reached, because the board's clock starts again at 0 after seven weeks
    if (!shut_ && l.leftOpenMs > 0 && now - changedAt_ >= l.leftOpenMs) longOpen_ = true;
    if (shut_ || l.leftOpenMs == 0) longOpen_ = false;
  }

  // When the settings were changed, works the level out again from the last distance, so that the
  // change shows at once.
  void use(const Limits& l) {
    const bool same = l.emptyMm == used_.emptyMm && l.fullMm == used_.fullMm && l.thresholdPercent == used_.thresholdPercent;
    if (same || mm_ == 0) return;
    used_ = l;
    level_ = permille(mm_, l);
    full_ = fullBefore_ = level_ >= l.thresholdPercent * 10;
  }

  // Never with the lid open: the sensor would then see the room.
  bool due(uint32_t now) const { return known_ && shut_ && now - plannedAt_ >= wait_; }

  void saw(const Look& look, const Limits& l, uint32_t now) {
    plan(now, kLookAnyway);
    if (!look.answered || look.seen < kZonesNeeded) return missed(now);
    misses_ = 0;

    uint32_t sum = 0;
    uint8_t covered = 0;
    for (uint8_t i = 0; i < look.seen; i++) {
      sum += look.mm[i];
      if (look.mm[i] < kCoveredMm) covered++;
    }
    const bool isCovered = covered > look.seen / 2;
    // Dirt on the window looks like a bin that is full to the brim. A bin that was well filled may be
    // just that. One that was nearly empty a moment ago more likely has a dirty window or a loose bag.
    if (isCovered && (level_ < 0 || level_ < kPlausiblePermille)) {
      if (coveredBefore_) windowCovered_ = true;
      else plan(now, kConfirm);
      coveredBefore_ = true;
      return;
    }
    coveredBefore_ = false;
    windowCovered_ = false;

    mm_ = sum / look.seen;
    used_ = l;
    level_ = permille(mm_, l);
    if (level_ < 0) {
      full_ = fullBefore_ = false;
      return;
    }
    const int32_t limit = l.thresholdPercent * 10;
    if (level_ >= limit) {
      if (full_ || fullBefore_) full_ = true;
      else plan(now, kConfirm);  // a bag that stands up may still sink
      fullBefore_ = true;
    } else {
      fullBefore_ = false;
      if (level_ < limit - kHysteresisPermille) full_ = false;
    }
  }

  bool hasLevel() const { return level_ >= 0; }
  int16_t levelPermille() const { return level_; }
  uint16_t distanceMm() const { return mm_; }  // 0: not measured yet
  bool full() const { return full_; }
  bool leftOpen() const { return longOpen_; }
  // Something wants looking at: the window is covered, or the sensor sees nothing or does not answer.
  bool fault() const { return windowCovered_ || misses_ >= kMissesForFault; }

 private:
  void plan(uint32_t now, uint32_t wait) {
    plannedAt_ = now;
    wait_ = wait;
  }
  void missed(uint32_t now) {
    if (misses_ < 255) misses_++;
    if (misses_ < kMissesForFault) plan(now, kConfirm);
  }

  bool known_ = false, shut_ = false, longOpen_ = false;
  uint32_t changedAt_ = 0, plannedAt_ = 0, wait_ = 0;
  int16_t level_ = -1;
  uint16_t mm_ = 0;
  Limits used_ = Limits();         // the settings that level_ was worked out with
  bool full_ = false, fullBefore_ = false;
  bool coveredBefore_ = false, windowCovered_ = false;
  uint8_t misses_ = 0;
};

// What the receiver was last told, to know when there is news.
class News {
 public:
  bool waiting(const Watch& w) const { return differs(told_, stateOf(w)); }
  void sending(const Watch& w) { onItsWay_ = stateOf(w); }
  void sent(bool arrived) {
    if (arrived) told_ = onItsWay_;
  }

 private:
  struct State {
    int16_t level = -1;
    bool full = false, leftOpen = false, fault = false;
  };
  static State stateOf(const Watch& w) {
    State s;
    s.level = w.levelPermille();
    s.full = w.full();
    s.leftOpen = w.leftOpen();
    s.fault = w.fault();
    return s;
  }
  static bool differs(const State& a, const State& b) {
    if (a.full != b.full || a.leftOpen != b.leftOpen || a.fault != b.fault) return true;
    if ((a.level < 0) != (b.level < 0)) return true;
    const int16_t step = a.level > b.level ? a.level - b.level : b.level - a.level;
    return step >= kNewsPermille;
  }
  State told_, onItsWay_;
};

}  // namespace bin
