// Bin level sensor: Seeed XIAO nRF52840 + Wio-SX1262 + a VL53L1X distance sensor and a tilt switch.
// It hangs under the bin's lid and looks down at the waste. The tilt switch tells it when the lid is
// open, so that it doesn't measure the room, and when somebody has just thrown something in. Working
// out the level is in bin_watch.h. Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which
// every sensor product shares.
#include "sensor_node.h"

#include "bin_watch.h"
#include "distance_sensor.h"
#include "tilt_switch.h"

TiltSwitch tilt(D0, TILT_CONNECTS_WHEN_SHUT);
DistanceSensor sensor(D7, D6);  // SDA, SCL
bin::Watch watch;
bin::News news;

bin::Limits limits() {
  bin::Limits l;
  l.emptyMm = setting(sensorlink::kEmptyMm);
  l.fullMm = setting(sensorlink::kFullMm);
  l.thresholdPercent = setting(sensorlink::kThreshold);
  l.leftOpenMs = setting(sensorlink::kDoorDelayMin) * bin::kMinute;
  return l;
}

void prepareSensor() {}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps.
bool reportNow() {
  const bin::Limits l = limits();
  watch.lid(tilt.shut(), l, millis());
  const bool due = watch.due(millis());
  if (!due && !news.waiting(watch)) return false;
  // Only now, because measuring the battery every second would cost more than looking at the switch
  if (readBatteryMv() < BATTERY_STOP_MV) return false;
  if (due) {
    const bin::Look look = sensor.look();
    watch.saw(look, l, millis());
  }
  return news.waiting(watch);
}

void measure(sensorlink::Report& report, float) {
  watch.use(limits());  // new settings may have come since the last look
  news.sending(watch);
  if (watch.hasLevel()) report.values.add(sensorlink::kLevel, watch.levelPermille());
  report.values.add(sensorlink::kFull, watch.full());
  if (watch.distanceMm() > 0) report.values.add(sensorlink::kDistance, watch.distanceMm());
  report.values.add(sensorlink::kLeftOpen, watch.leftOpen());
  report.values.add(sensorlink::kSensorFault, watch.fault());
}

void reported(bool delivered) { news.sent(delivered); }

void setup() { beginNode(); }
void loop() { runNode(); }
