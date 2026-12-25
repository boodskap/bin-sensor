"""Bin level sensor board for its own tub. x and y are the tub's own (as in tub.part.txt)."""
from boardkit import Board, run
b = Board("bin_sensor", "Bin level sensor board",
          outline=[(-6.0, 41.8), (46.0, 41.8), (46.0, 72.6), (-6.0, 72.6)],
          radius=1.0, holes=[(-3.0, 44.0, 2.2), (43.4, 44.0, 2.2), (-3.0, 70.5, 2.2), (43.4, 70.5, 2.2)],
          notes=["Pins as in bin_sensor.ino: D0 tilt switch (firmware's pull-up), D6 SCL, D7 SDA."])
b.core(xiao=(17.7, 57.25), wio=(36.3, 57.25), rot=0, d0="LID", d6="SCL", d7="SDA")
b.battery(plug=(3.0, 48.6), fet=(32.8, 64.2), res=(37.6, 64.2))
b.radio_caps(c10u=(32.8, 60.4), c100n=(37.6, 60.4))
B = "Battery, protected against a reversed plug"
b.add("C3", "Device:C_Polarized", "Capacitor_THT:CP_Radial_D8.0mm_P3.50mm", "470uF 10V", {1: "BAT+", 2: "GND"}, (2.1, 66.6), 0, "470 uF 10 V, 8 mm across, lead spacing 3.5 mm",
      "Electrolytic capacitor, carries the unit over a slam", B, {1: "+"})
b.jst("J2", "XH", 4, "DISTANCE", {1: "+3V3", 2: "GND", 3: "SCL", 4: "SDA"}, (-2.4, 55.6), 0, {1: "3V", 2: "G", 3: "CL", 4: "DA"}, "Distance sensor (VL53L1X board)")
B = "Tilt switch: lid open or shut"
b.wires("J3", 2, "TILT", {1: "TILT", 2: "GND"}, (-3.4, 63.2), 0, {}, B)
b.res("R2", "1k", {1: "LID", 2: "TILT"}, (32.8, 51.0), 0, block=B)
run(b)
