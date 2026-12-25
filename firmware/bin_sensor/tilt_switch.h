// A ball tilt switch between a pin and GND, with 1 k in one wire. Tells whether the lid is shut.
#pragma once
#include <Arduino.h>

class TiltSwitch {
 public:
  TiltSwitch(uint8_t pin, bool connectsWhenShut) : pin_(pin), connectsWhenShut_(connectsWhenShut) {}

  // The ball rattles when the lid slams, so a change counts only after three equal looks in a row.
  // Called about once a second.
  bool shut() {
    const bool now = connected() == connectsWhenShut_;
    if (now == shut_) same_ = 0;
    else if (++same_ >= kLooks) {
      shut_ = now;
      same_ = 0;
    }
    return shut_;
  }

 private:
  static constexpr uint8_t kLooks = 3;

  bool connected() const {
    // The pull-up is on for a moment only: through a closed switch it would drain the battery.
    pinMode(pin_, INPUT_PULLUP);
    delayMicroseconds(50);
    const bool low = digitalRead(pin_) == LOW;
    pinMode(pin_, INPUT_PULLDOWN);  // no current either way, and never floating
    return low;
  }

  const uint8_t pin_;
  const bool connectsWhenShut_;
  bool shut_ = false;
  uint8_t same_ = 0;
};
