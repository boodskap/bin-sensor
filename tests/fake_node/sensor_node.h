// Stands in for the shared sensor_node.h: settings, a battery, and no radio.
#pragma once
#include <map>

#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

extern uint16_t fakeBatteryMv;
extern uint32_t batteryReads;
inline uint16_t readBatteryMv() { batteryReads++; return fakeBatteryMv; }
// Settings as they were changed by the test, or else the first ones from config.h
extern std::map<uint8_t, int32_t> fakeSettings;
inline int32_t setting(uint8_t code) {
  if (fakeSettings.count(code)) return fakeSettings[code];
  for (const sensorlink::Item& i : PRODUCT_SETTINGS) if (i.code == code) return i.value;
  return 0;
}
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
