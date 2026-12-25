// Stands in for Pololu's VL53L1X library, over a pretend sensor and what lies below it.
#pragma once
#include "Wire.h"

class VL53L1X {
 public:
  enum DistanceMode { Short, Medium, Long, Unknown };
  enum RangeStatus : uint8_t { RangeValid = 0, SigmaFail = 1, SignalFail = 2, RangeValidMinRangeClipped = 3, OutOfBoundsFail = 4, WrapTargetFail = 7, None = 255 };
  struct RangingData { uint16_t range_mm; RangeStatus range_status; };
  RangingData ranging_data = {};

  void setTimeout(uint16_t) {}
  bool init();
  bool setDistanceMode(DistanceMode) { return true; }
  bool setMeasurementTimingBudget(uint32_t) { return true; }
  void setROISize(uint8_t, uint8_t) {}
  void setROICenter(uint8_t spad) { centre_ = spad; }
  uint16_t readSingle();
  bool timeoutOccurred() { const bool t = timedOut_; timedOut_ = false; return t; }

 private:
  uint8_t centre_ = 0;
  bool timedOut_ = false;
};
