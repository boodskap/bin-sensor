// Looks at the waste with a VL53L1X laser distance sensor. Uses Pololu's VL53L1X library.
// The sensor's view is a cone of about 27 degrees. It is measured in four quarters, because waste
// lies in heaps and one narrow spot would often miss them.
#pragma once
#include <VL53L1X.h>
#include <Wire.h>

#include "bin_watch.h"

class DistanceSensor {
 public:
  DistanceSensor(uint8_t dataPin, uint8_t clockPin) : dataPin_(dataPin), clockPin_(clockPin) {}

  // Takes about half a second. The sensor is set up afresh each time, so that it recovers by itself
  // if a slam or a loose wire has upset it. Between looks its chip sleeps, and draws a few microamps.
  bin::Look look() {
    bin::Look result;
    if (!wiresFree()) return result;
    Wire.setPins(dataPin_, clockPin_);
    Wire.begin();
    Wire.setClock(100000);
    chip_.setTimeout(300);
    if (chip_.init()) {
      chip_.setDistanceMode(VL53L1X::Short);  // up to 1.3 m, and the least disturbed by light
      chip_.setMeasurementTimingBudget(50000);
      chip_.setROISize(8, 8);
      // Middles of the four quarters, from the table in ST's manual UM2555
      static const uint8_t middles[bin::kZones] = {163, 227, 92, 28};
      bool timedOut = false;
      for (const uint8_t middle : middles) {
        chip_.setROICenter(middle);
        const uint16_t mm = median(timedOut);
        if (mm != kNothing) result.mm[result.seen++] = mm;
      }
      result.answered = !timedOut;
    }
    Wire.end();
    return result;
  }

 private:
  static constexpr uint16_t kNothing = 0xFFFF;

  // With a wire pulled LOW, the Wire library would wait for ever and the sensor would fall silent.
  bool wiresFree() const {
    pinMode(dataPin_, INPUT_PULLUP);
    pinMode(clockPin_, INPUT_PULLUP);
    delay(1);
    // A chip that was cut off in the middle of an answer lets go after nine clock pulses.
    for (uint8_t i = 0; i < 9 && digitalRead(dataPin_) == LOW; i++) {
      pinMode(clockPin_, OUTPUT);
      digitalWrite(clockPin_, LOW);
      delayMicroseconds(10);
      pinMode(clockPin_, INPUT_PULLUP);
      delayMicroseconds(10);
    }
    const bool free = digitalRead(dataPin_) == HIGH && digitalRead(clockPin_) == HIGH;
    pinMode(dataPin_, INPUT);
    pinMode(clockPin_, INPUT);
    return free;
  }

  // The middle one of three readings. A reading without a clear echo counts as very far.
  uint16_t median(bool& timedOut) {
    uint16_t r[3];
    for (uint16_t& reading : r) {
      const uint16_t mm = chip_.readSingle();
      if (chip_.timeoutOccurred()) timedOut = true;
      const VL53L1X::RangeStatus status = chip_.ranging_data.range_status;
      const bool good = status == VL53L1X::RangeValid || status == VL53L1X::RangeValidMinRangeClipped;
      reading = good && !timedOut ? mm : kNothing;
    }
    const uint16_t low = r[0] < r[1] ? r[0] : r[1], high = r[0] < r[1] ? r[1] : r[0];
    return r[2] < low ? low : r[2] > high ? high : r[2];
  }

  const uint8_t dataPin_, clockPin_;
  VL53L1X chip_;
};
