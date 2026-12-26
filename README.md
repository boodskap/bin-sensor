# Bin Level Sensor

A small battery box that hangs under the lid of a plastic bin, looks down at the waste and tells you how full the bin is. You can print and build it yourself.

| From below: a plain floor with one window | From above, with the lid mount and the inner lid off |
|---|---|
| ![The unit from below, with its flush window](docs/images/from_below.png) | ![Tilt switch, distance sensor and radio side by side, with the battery pack below them](docs/images/inside.png) |

It hangs 31 mm deep under the lid. On the lid it takes 114 × 118 mm, and 20 mm more in front for sliding it off.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!WARNING]
> - **There is a lithium battery above your waste.** Never use it in a bin that may get hot ash, cigarette ends, coals or solvents.
> - Charge the battery pack outside the bin, never in it.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Measures how full the bin is**, from 0 to 100 %, about 20 seconds after each time the lid shuts, and once an hour besides.
- **Tells you when the bin is full**, from 85 % on. It looks again three minutes later before it says so, because a bag that stands up may still sink.
- **Tells you when the lid was left open** for 15 minutes.
- **Notices a dirty window.** If something sits right on the window of a bin that was not nearly full, it reports a fault and keeps the last level.
- **Works without wires and Wi-Fi.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the news on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway.
- **Has no camera.** It measures only distances.

```mermaid
flowchart LR
  A[Waste in the bin] --> B[Bin level sensor]
  L[Lid opens and shuts] --> B
  B -- LoRa --> R[Home receiver]
  B -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## How it fits together

![Cutaway of the sensor under the lid of a bin, with the side cut away to show the tilt switch, distance sensor, radio and battery above the waste](docs/images/cutaway.png)

![Exploded view of the bin level sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the bin is drawn much shallower than a real one. Bolts, screws, wires, the antenna, the foam seal, the safety cord and the magnetic contacts are not shown. They show the hand-wired version. The [circuit board](#circuit-board) takes the place of the loose radio.

## Which bins it fits

- **Plastic only.** A steel bin or lid blocks the radio.
- **25 to 120 cm deep**, measured from the window to the bottom. The sensor is set to its short range, up to about 1.3 m, where light disturbs it least.
- **A stiff lid that hinges**, with a flat space of about 134 × 118 mm underneath, the longer side from hinge to front. The lid must lie flat when it is shut and tip by at least 60° when it opens, because a tilt switch tells the two apart.
- **Not a swing lid, a sliding lid, or a lid that you take off.** The tilt switch can't tell what those do.
- **Indoors or under a roof.** The seal should keep splashes and drips out, but it is not waterproof, and the lid gets four bolt holes.

## Dirt, slams and falling

| Worry | What the design does about it |
|---|---|
| Wet waste and splashes | The side that faces the waste is closed: no screws, slots or sockets. The window is glued in flush, and a foam seal closes the rim against the lid mount |
| Dirt on the window | It is level with the floor, so one wipe cleans both. The unit reports `sensor_fault` when something covers it |
| The lid slams | The four bolts go through the hooks and hold their printed layers together. A capacitor carries the electronics over the moment when the battery's contacts shake |
| The unit drops into the waste | Four hooks hold it, a spring catch keeps it from sliding, and a safety cord holds it if both fail |
| The battery drops into the waste | The pack lies in the tub with its open side up against the lid mount. Even if its own catch lets go, it has no way out |

### Simulated strength

We simulated the PETG parts at 45 °C, for a print with 5 walls and 100 % infill. A slam is taken as 120 times the unit's weight, which is about 210 N with the circuit board. **These are estimates from a computer. They are not a physical test.**

| Load | Part | Margin, typical print | Our target |
|---|---|---|---|
| Slam, 210 N | Lid mount with its hooks | 6.2 times | 3 |
| Slam, 210 N | Tub with its shoulders | 3.3 times | 3 |
| Pull of 30 N along the slide | Catch on the lid mount | 2.3 times | 2 |

The simulation led to these changes: the bolts moved from the plate's corners into the hooks, the tub's long walls and shoulders got thicker, its floor got six bars and a rib, and the catch got a slope at its root. A poorly printed catch could still break under that pull, which is one more reason for the safety cord. Repeated slams, cold, and drops on the floor were not simulated.

## Parts and cost

About **₹3,160** before delivery. Prices were on Indian shops' pages or in search results in December 2026, and those marked "est." are our estimates. The circuit board and its small parts are not in this sum, because they depend on the maker and the number you order. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| VL53L1X laser distance sensor board, about 25 × 10.5 mm ([Quartz Components](https://quartzcomponents.com/products/nano-a000005), ₹480 and GST, or [Probots](https://probots.co.in/vl53l1x-tof-laser-ranging-sensor-module.html), ₹799) | 566 |
| SW-520D ball tilt switch ([Sunrom](https://sunrom.com/p/sw520d-sw-520d-tilt-sensor)) | 9 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Capacitor 470 µF, 6.3 V or more, at most 8 mm thick, and a 1 kΩ resistor | 15 (est.) |
| Clear acrylic, 1 mm thick, for a window of 28 × 14 mm | 50 (est.) |
| Four M4 × 25 mm pan head bolts, stainless, with 8 washers of 9 mm and 4 locking nuts | 60 (est.) |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk | 30 (est.) |
| For the circuit board: four M2 × 5 mm screws, **no longer** | 10 (est.) |
| About 206 g of PETG filament | 235 (est.) |
| Closed-cell foam tape 2 mm thick, 2 mm nylon cord, wire, heat-shrink tube, epoxy | 160 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

Why not an ultrasonic sensor? The sealed kinds see a wide cone, so in a small bin they would measure the wall or the bag's edge. They also cost two to three times as much.

## Printing

> [!TIP]
> Print one battery pack first and try its latch.
>
> Measure the parts before you print the rest, because their sellers do not state every size. The contacts, the distance sensor's board and the tilt switch are `contact_l`, `contact_w`, `board_l` and `tilt_d` in [`tub.part.txt`](hardware/source/tub.part.txt), and the charger board is `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm. Do not press in a larger one.

Use PETG with 0.2 mm layers, or ASA, which we did not simulate. Do not use PLA. Nothing needs supports, and the files already lie the right way up.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls and infill |
|---|---|---|
| `tub.stl`, `lid_mount.stl` | 1 each | **5 walls, 100 %**: they carry the load |
| `inner_lid.stl` | 1 | 4 walls, 30 % |
| `pack_shell.stl` | 1, and 1 more for a spare pack | 4 walls, 30 % |
| `pack_cover.stl` | 1, and 1 more for a spare pack | 4 walls, 60 % |

[`bin_sensor_plate_1.3mf`](hardware/bin_sensor_plate_1.3mf) and [`bin_sensor_plate_2.3mf`](hardware/bin_sensor_plate_2.3mf) hold them all, with these settings. [`bin_sensor.step`](hardware/bin_sensor.step) is for changing them in a CAD program.

> **Downloaded the tub before 27 December 2026?** In the older one, two screw heads of the battery pack's cover have only 0.1 mm of room beside a bar. If the pack does not click in, file 1 mm off that bar at the two places, or print `tub.stl` again.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

Also as a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Capacitor +, − (the striped side) | XIAO BAT+, BAT− pads |
| Distance sensor VIN (or VCC), GND | 3V3, GND |
| Distance sensor SCL, SDA | D6, D7 |
| Tilt switch | Between D0 and GND, with 1 kΩ in one of its wires |

> [!IMPORTANT]
> **Cut one pin before you plug the two boards together.** The radio board has its own 10 kΩ resistor from D0 to 3V3. With D0 connected to it, the tilt switch would drain the battery all day.
> 1. On the XIAO, cut the D0 pin flush with its black plastic strip, so that it can't enter the radio board. D0 is the first pin on the left with the USB socket at the top. If the strip isn't soldered yet, pull that one pin out of it instead.
> 2. Solder the tilt switch's wire to D0 on the XIAO itself.
> 3. Plug the boards together and measure between D0 and 3V3, with no battery and no USB, before you connect the switch. The meter must **not** show about 10 kΩ.

Leave the distance sensor's other pins free. The radio board uses D1 to D5 and D8 to D10. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#bin-level-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The distance sensor stays on its own board, over the window. The pictures of the radio boards are simplified, and the tilt switch at J3 is not drawn.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/bin_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

It measures 52 × 30.8 mm. Two things differ from the hand wiring:

- **D0 needs no cutting.** The board does not join D0 to the radio board, so the 10 kΩ resistor there can't drain the battery. Never plug the radio board straight onto the XIAO when you use this board.
- **A transistor (Q1) keeps a battery that is connected the wrong way round away from the XIAO.** It adds almost no current. Check the polarity with a meter all the same.

| Plug or holes | What goes there |
|---|---|
| J1 BATTERY, JST PH, 2 pins | The spring contacts in the tub, + and − as marked |
| J2 DISTANCE, JST XH, 4 pins | Distance sensor: 3V to VIN, G to GND, CL to SCL, DA to SDA |
| J3 TILT, two holes | The tilt switch itself, upright with its legs down. Either way round |

| File in [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| `bin_sensor.kicad_pro`, `.kicad_sch`, `.kicad_pcb`, `lib` | Editing in KiCad 9 |
| [`fabrication/bin_sensor_gerbers.zip`](hardware/pcb/fabrication/bin_sensor_gerbers.zip) | The board maker |
| `fabrication/bin_sensor_parts_list.csv`, `bin_sensor_placement.csv` | Having the small parts fitted. Shop part numbers are left empty, because we could not check them |
| [`fabrication/bin_sensor_schematic.pdf`](hardware/pcb/fabrication/bin_sensor_schematic.pdf), `bin_sensor_assembly_drawing.pdf` | Reviewing and building |
| `bin_sensor.step` | The board in 3D |

**To order**, send the gerbers with these choices: 2 layers, 1.6 mm thick, lead-free finish. If the maker also fits the small parts, check each part's direction in their preview. The two sockets, the XIAO, the radio board and the tilt switch are soldered by hand.

**Measure a radio kit before you order.** The height of the radio board's sockets (8.5 mm), the thickness of both boards (1.2 mm) and the length of the pins are our estimates.

### Building the board

1. Solder the small parts, then the capacitor C3 with its plus at the +, then the sockets. Push the tilt switch down to the board so that it stands straight, and solder it.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes, plus to +. Check that the wires touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two rows of 7 pins for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Before the battery comes near, check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Give it power from USB first, without the battery, and load the program. Then check the battery's polarity with a meter, take the USB cable off, and plug the battery in.

In the tub, the board lies on the four low posts beside the distance sensor, with the plugs toward the sensor. Cut all solder pins underneath to 2 mm or less. Longer screws than M2 × 5 would come through the floor. The tub's tilt switch socket stays empty.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **VL53L1X 1.3.1 by Pololu**.
3. **Check the tilt switch with a meter.** Hold it with its legs down, as it stands in the tub while the lid is shut. If its legs are *not* connected then, set `TILT_CONNECTS_WHEN_SHUT` in `config.h` to `false`. Sellers disagree about this part.
4. Open `firmware/bin_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

## Putting it together

First load the firmware and try everything on the table.

1. **Window.** Cut the acrylic to 28 × 14 mm, round its corners and glue it into the seat in the tub's floor with a thin, unbroken line of clear epoxy. Keep the glue out of the middle. Superglue leaves a white haze. When it is hard, put some water on the window and check that none gets in.
2. **Contacts.** Glue the spring half into the tub's tower, with its wires led out through the opening.
3. **Distance sensor.** Solder wires straight to the board, without its header pins. Peel the film off the chip if there is one. Lay the board on its two pads **with the chip facing the window**, and fix its ends with a little glue. The chip must be as close to the window as the pads allow, or its own light will dazzle it.
4. **Tilt switch.** With the circuit board it is already on the board. Otherwise push it into its socket with the legs down. They come out through the slit.
5. **Radio.** With the [circuit board](#circuit-board), screw it onto its four posts and plug in the distance sensor and the battery contacts, instead of this step's hand wiring. Without it, check once more that D0 was cut and measured as described under Wiring. Stick the XIAO to the floor beside the sensor, and lead the antenna along the outer wall. Insulate every joint, tie the wires down so that a slam can't shake them loose, and screw on the inner lid with the countersunk screws.
6. **Pack.** Wire the cell red to B+, black to B−, and OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself. No screw or wire end may touch the cell.
7. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
8. **Seal.** Stick foam tape along the middle of the tub's rim, in one piece with a tight joint. Stick a soft piece, about 3 mm thick, above the pack on the lid mount, so that the pack can't rattle.

### In the bin

1. Hold the lid mount under the lid, near its middle, **with the cord's small hole toward the edge that you lift**. The tub then slides off upward when the lid is open, so gravity keeps it in. Leave 20 mm free on that side.
2. Mark and drill four 4.5 mm holes. Push the bolts up through the hooks with a washer under each head, and fasten them with a washer and a locking nut on top of the lid. For a lid thicker than 3 mm take longer bolts. File off or cover any sharp thread.
3. Tie the safety cord to the eye on the tub and to the hole in the mount. Leave it just long enough to slide the tub off, about 60 mm.
4. Lift the tub between the hooks and slide it down until the catch clicks. **Pull at it hard, and then slam the lid ten times over an empty bin, before you trust it.**

## Teaching it your bin

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there.
2. Put an empty bag into the bin and shut the lid. After half a minute the unit measures. Its first `distance_mm` arrives by itself.
3. Open the card's settings and copy that reading into `empty_mm`. This also takes out part of the error that the window causes.
4. Set `full_mm` to the distance from the window to the waste when you would call the bin full. Keep at least 100 mm.
5. Throw something large in, shut the lid, and see whether the level fits.

| Name | Meaning |
|---|---|
| `level_percent` | how full the bin is |
| `full` | the level has passed the threshold. It ends 10 points below it |
| `distance_mm` | from the window to the waste, as the average of four directions |
| `left_open` | the lid has been open for longer than the set time |
| `sensor_fault` | the window is covered, or the sensor saw nothing or did not answer three times |
| `battery_mv`, `battery_low` | its battery |

### Settings

| Name | First value | Meaning |
|---|---|---|
| `empty_mm` | 600 | From the window to the bottom of the empty bin |
| `full_mm` | 120 | From the window to the waste when the bin is full |
| `threshold` | 85 | Report `full` from this many percent |
| `door_delay_min` | 15 | Report `left_open` after this many minutes, 0 for never |
| `period_s` | 7200 | Time between reports when nothing happens. News is told at once |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the program again.

## What it can't do

- **It sees a cone, not the whole bin.** At 60 cm the cone is about 29 cm wide. Waste piled up along one wall can be missed.
- **Bags that stand up look like a full bin.** Press them down, or fold their edge over the rim.
- **Clear plastic, glass and water** reflect the light badly, and very black waste reflects little. Readings can then be too long or missing.
- **The window costs accuracy.** A little light comes back from it, which can shorten distances. We expect errors of a few centimetres in the middle of the range, and that is not measured.
- **A lid that is open for less than three seconds** may not be noticed. The hourly look finds that waste later.
- **Reports can get lost**, so don't rely on it where an overflowing bin would do harm.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"empty_mm": 540}`. `{"link": "receiver"}` goes back to the home receiver.

## Battery

**Expected life: about 10 to 18 months on one charge.** This is a calculation and not a measurement, from about 1500 usable mAh and 50 looks a day:

| Use | mAh a day |
|---|---|
| The cell's own loss | 1.5 |
| Sleeping, and looking at the tilt switch every second | 0.7 |
| The distance sensor, asleep. It depends on the board's voltage regulator | 0.15 to 2.4 |
| Looks at the waste, half a second each | 0.2 |
| About 20 reports | 0.2 |
| **Together** | **about 2.8 to 5** |

**When you wire by hand, this needs the cut D0 pin** from the wiring steps. Without the cut, the tilt switch draws about 0.3 mA whenever the lid is shut, some 7 mAh a day more, and the battery lasts only about 4 to 5 months.

Sums like these tend to be hopeful. Measure your own board. The receiver says when the battery is low.

To charge:

1. Open the bin's lid. Hold the tub, pull the fin on the lid mount away from it, slide the tub off, and untie the cord.
2. Outside the bin, press the button at the pack's end toward the pack, and lift that end out.
3. Plug a standard USB cable and charger into the pack. It takes two to three hours. With a second pack, the sensor is back at work at once.
4. Tabs in first, then press the other end down until it clicks. Tie the cord, slide the tub on, and listen for the catch.

> [!WARNING]
> - Charge the pack where you can see it, on a hard surface, at room temperature.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.
> - Do not use a swollen, dented, wet or unprotected cell. If the pack bulges or its cover no longer sits flat, stop using it.

## Cleaning

Wipe the window and the floor of the tub with a soft damp cloth and a drop of dish soap each time you wash the bin, and whenever `sensor_fault` shows. **No alcohol, solvents or scouring powder**: they make acrylic cloudy. **Slide the unit off before you hose the bin out.** Wear gloves, look at the catch, the cord and the seal, and change them when they are worn. After cleaning, open and shut the lid, and the fault should end within a minute.

## Privacy and radio

- Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. Somebody nearby could learn when you use the bin. LoRaWAN encrypts them.
- The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.
- The sensor's maker rates its invisible laser as Class 1, which is safe for the eyes in normal use. Don't remove the chip's cover.

## Packaging

![The open box from above, with the bin sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 235 x 170 x 90 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

It is meant as a starting point that a company can take further.

- **Test first:** real slams by the thousand, warm and cold; drops; how well the seal keeps wet waste, cleaning water and insects out; how well it measures with different waste, bags and bin shapes; how fast the window gets dirty; the error that the window causes; the magnetic contacts during a slam; the radio's range with the bin full of wet waste; the real current.
- **Improve:** measure the window's own reflection once and subtract it, which the sensor's maker describes. An infrared window with an easy-clean coating and a divider between the sensor's two eyes. A sealed, washable unit that charges through closed contacts or without any. One circuit board that holds everything, with its own certified radio module, in place of the bought boards. An accelerometer in place of the ball switch, which would also suit swing lids. A guess of the day when the bin will be full. For street and factory bins: a lithium thionyl chloride cell, a stronger case, a temperature warning for fire, and routes for the collectors.
- **Case:** injection-moulded, flame-retardant and easy to wash, tested to IP65 or better (IEC 60529) and for impact (IEC 62262).
- **Look into, for India:** WPC equipment type approval for the radio, BIS registration for the cell (IS 16046 Part 2), laser safety (IEC 60825-1), and the rules for battery and electronic waste. Elsewhere, for example CE with the Radio Equipment Directive, or FCC. Rules change, so ask a test laboratory for the current list.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/bin_sensor`](firmware/bin_sensor) | The program. `bin_sensor.ino`, `bin_watch.h`, `distance_sensor.h` and `tilt_switch.h` are about the bin. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the circuit board in `pcb`, and in `source` the 3D model, its simulated tests and the settings of the pictures |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license, and [Pololu's VL53L1X library](https://github.com/pololu/vl53l1x-arduino), which has the BSD 3-clause license.
