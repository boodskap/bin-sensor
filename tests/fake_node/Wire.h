// Stands in for the Wire library: only remembers whether the bus is on.
#pragma once
#include "Arduino.h"

struct TwoWire {
  bool on = false;
  uint8_t data = 0, clock = 0;
  void setPins(uint8_t dataPin, uint8_t clockPin) { data = dataPin; clock = clockPin; }
  void begin() { on = true; }
  void end() { on = false; }
  void setClock(uint32_t) {}
};
extern TwoWire Wire;
