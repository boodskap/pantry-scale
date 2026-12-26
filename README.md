# Pantry Scale

Tells you when to buy more rice, flour, dal or sugar. A small flat scale stays under the container on the shelf, and a unit on the wall sends the weight by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway. The receiver can pass it on to [Boodskap](https://boodskap.io), an IoT platform.

![A container of rice on the scale, with the wall unit beside it](docs/images/in_use.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

## What it does

- **What is left** in percent and kilograms, and the **days** it will last. It learns how much your home uses in a day.
- **Time to buy more:** a warning on the receiver when less than 1 kg is left. You choose the amount.
- **No false alarms while you cook.** A sudden change is looked at once more, 2 minutes later, before it counts.
- **Filling up needs no button.** The next reading simply finds more in the container.
- **Your own container.** Any jar, tin or box with a flat bottom up to about 200 mm across, and up to 15 kg with what is in it.
- **Long battery life, and easy charging.** The battery pack snaps out and charges from any USB-A charger with a USB-C cable.
- **Home receiver or LoRaWAN,** and you can switch it later without opening it.

There is no solar panel, because a kitchen shelf is too dark for it. One scale weighs one container.

```mermaid
flowchart LR
  A[Scale with one load cell] -- thin cable --> W[Wall unit]
  W -- LoRa --> R[Home receiver]
  W -- LoRaWAN --> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[How it fits together](#how-it-fits-together) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery life](#battery-life) · [Limits and cautions](#limits-and-cautions) · [Other sizes](#other-sizes) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the scale in use, with a container of rice on it and the wall unit beside it](docs/images/cutaway.png)

The load cell is a metal bar. One end is screwed to the base and the other to the top, so all the weight goes through it and bends it a little. The wall unit is drawn without its lid here. The scale taken apart:

![Exploded view of the scale with every part named](docs/images/exploded.png)

And the wall unit with its snap-out battery pack:

![Exploded view of the wall unit with its parts named](docs/images/exploded_wall_unit.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the cables, most screws and the magnetic contacts are left out.

## Parts and cost

About **₹2,430** for the electronics and the battery, plus about ₹1,260 for the printed parts, screws and feet, before delivery. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors. These are prices from Indian shops, seen in December 2026. The ones marked "est." are our estimates. Check price and stock before you order.

| Part | Qty | About ₹ |
|---|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| Bar load cell, **20 kg**, 80 × 12.7 × 12.7 mm, type YZC-133, four wires (seen at Indian Hobby Center) | 1 | 249 |
| HX711 load cell amplifier board ([ibots](https://ibots.in/?p=23808)) | 1 | 62 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 1 | 339 |
| TP4056 charger board, USB-C, with protection ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 1 | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 1 | 149 |
| Push button PBS-110, normally open, 7 mm thread ([FlyRobo](https://www.flyrobo.in/pbs-110-push-button-switch-press-through-green)) | 1 | 29 |
| 4-core shielded signal cable, up to 5.5 mm thick, 1.5 m | 1 | 60 (est.) |
| PETG filament, about 1,050 g | | 1,050 (est.) |
| For the load cell: M5 × 20 mm pan head with ordinary washer (2), M4 × 20 mm pan head with 12 mm washer (2), M4 × 12 mm pan head (1, the stop screw) | | 40 (est.) |
| For the wall unit: M2.5 × 8 mm pan head (3), M2.5 × 8 mm countersunk (4) | | 40 (est.) |
| For the wall: 4 mm pan head screws (2) and 3.5 mm countersunk screws (2), with plugs | | 20 (est.) |
| Rubber feet, stick-on, 12 mm wide and 3 mm high | 8 | 60 (est.) |
| Neutral-cure silicone, cable ties, heat-shrink | | 50 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

You also need a soldering iron, a multimeter, and an unopened packet of known weight, such as 5 kg of rice.

## Printing

**Buy the load cell first, and measure it.** Makers differ in the length, the holes and the threads. Print [`00_fit_gauge_print_first.stl`](hardware/stl/00_fit_gauge_print_first.stl): the load cell should lie between the two rails with its threads over the four holes, and the button's thread should go through the round hole. We expect threads for M5 at one end and M4 at the other.

| File | Copies | Settings |
|---|---|---|
| `top`, `base` | 1 each | 5 walls, **100% infill**. They carry the weight |
| `spacer_print_2`, `screw_cover_print_2` | 2 each | solid |
| `case`, `lid`, `pack_shell`, `pack_cover` | 1 each | 4 walls, 25 to 30% infill |

PETG, 0.4 mm nozzle, 0.2 mm layers, no supports. Do not use PLA: it slowly gives way under a constant load. The STL files already lie the right way up, the top with its flat side on the bed. The three 3MF files hold all parts on plates for a 256 mm bed.

If your load cell differs, change `bar_l`, `bar_w`, `bar_h`, `hole_in`, `hole_out` or `top_screw` in [`top.part.txt`](hardware/source/top.part.txt), and `base_screw` in [`base.part.txt`](hardware/source/base.part.txt). The source files are in the Partdown language of Claude's 3D Builds. For other CAD programs there is [a STEP file](hardware/pantry_scale.step).

![The base with the load cell in its channel](docs/images/base.png)

## Wiring

Also as [a PDF](docs/wiring.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Load cell red | HX711 E+ |
| Load cell black | HX711 E− |
| Load cell green | HX711 A+ |
| Load cell white | HX711 A− |
| Cable shield | HX711 E−, in the wall unit only |
| HX711 VCC, GND, DT, SCK | XIAO 3V3, GND, D6, D7 |
| Push button | XIAO D0 (**cut its pin first**, see below) and GND |
| Cell + and − | TP4056 B+ and B− |
| TP4056 OUT+ and OUT− | Contacts in the pack's cover |
| Contacts in the case | XIAO BAT+ and BAT− pads |

**Before you join the XIAO and the radio board, cut off pin D0:**

1. D0 is the first pin on the left, with the USB socket at the top. Cut it flush with its black strip, so that it cannot enter the radio board. If the pin strip is not soldered yet, pull that one pin out of it instead. By Seeed's board files, the radio board has its own resistor and button on D0.
2. Solder the button's wire to D0 on the XIAO itself.
3. Join the boards. With no battery and no USB connected, measure between D0 and 3V3. The meter must not show about 10 kΩ. If it does, the pin still touches the radio board.

- **Wire colours differ between makers.** Go by the seller's data sheet. Swapped green and white wires do no harm, because the calibration notices it.
- On some HX711 boards E− is not joined to GND. Check with a meter, and join them if needed.
- Before you glue the magnetic contacts, check that plus meets plus and that the halves attract each other.
- The BAT pads are under the XIAO. Solder them before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#pantry-scale).

The board replaces the wiring above and the HX711 board, because the HX711 chip sits on it. The radio boards are the same bought ones, and the program does not change. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/pantry_scale_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Files:** [`hardware/pcb`](hardware/pcb) is a KiCad 9 project. [`fabrication`](hardware/pcb/fabrication) holds the Gerber files for the board maker, the parts list, the placement file, the [schematic](hardware/pcb/fabrication/pantry_scale_schematic.pdf), the assembly drawing and the reports of the rule checks.

**To order:** 2 layers, 1.6 mm thick, 65 × 29 mm, lead-free finish. Fill in the shop's part numbers yourself, and look at the maker's preview for each part's direction. You solder the sockets and the two radio boards by hand.

**Check first:** the HX711 circuit follows the usual one of the bought boards. We have not compared it with the maker's data sheet, so please do, and check the pin order of the SS8550 you buy (1 B, 2 E, 3 C). Measure your radio kit too: the height of its sockets (8.5 mm) and the thickness of its boards (1.2 mm) are our estimates.

| Plug | For |
|---|---|
| J1, JST PH, 2 pins | Battery contacts in the case, + and − |
| J2, JST XH, 4 pins | Load cell: E+ red, E− black and the cable's shield, A− white, A+ green |
| J3, JST XH, 2 pins | Push button |

**Put it together**

1. Solder the small parts, or have the board maker do it. Then solder the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Leave its D0 pin whole, because this board does not join it to the radio board. Put the XIAO on with the two wires through the inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them to 2 mm or less.
3. Solder two 1 × 7 pin rows for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Before the battery goes near it, check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB only at first, and load the program. The USB socket cannot be reached once the board is in the case.
6. Screw the case to the wall and fit the button. Lead the load cell's cable and the battery contacts' wires in, and put their plugs on.
7. Screw the board onto the three posts with **M2 × 5 mm** screws. A longer screw can come through the case.
8. With USB off, check the polarity of the battery plug with a meter, then push the plugs in. The board has a transistor against a swapped battery, but do not rely on it.

**What differs from the wired version:** no pin is cut, and the load cell gets a steady 3.1 V in place of what the bought HX711 board gives. Calibrate again if you change from one to the other. The same printed case fits both.

## Loading the firmware

The program loads from the Arduino IDE over USB-C, with the lid off. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/pantry_scale`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

## Assembly

1. Without the circuit board, cut pin D0 and check it with a meter, as described under [Wiring](#wiring). Then solder the electronics and test them on the table. Power the board from USB for this, not from the battery.
2. **The load cell onto the base.** Lay the end with the M5 threads on a spacer, over the two large holes of the base, with the wires on the side of the window in the channel. Which way the arrow on the load cell points does not matter here, because the calibration takes care of it. Put the two M5 screws with their washers in from below and tighten them well by hand. The other end must hang free.
3. **The cable.** Join the load cell's wires to the cable and cover every joint with heat-shrink. Lead the wires out through the window in the channel, and lay the cable in the slot. Pull a cable tie tight around it through the two small holes, so that a tug does not reach the joints. Nothing may stand up and touch the top.
4. **The top.** Lay the second spacer on the free end, and set the top over it. Put the two M4 screws with their wide washers in from above. The gap around the edge should be the same everywhere.
5. **The stop screw.** Turn the M4 × 12 screw into the small hole in the base from below, slowly and gently, just until it touches the load cell. Then turn it back by three quarters of a turn, which leaves about half a millimetre. It catches the load cell if somebody leans on the scale.
6. **The feet.** Stick four feet in the shallow seats near the middle and four under the corners.
7. **The wall unit.** Screw the empty case to the wall or the side of a cupboard with four screws, the cable hole downward: two pan head screws in the holes behind the pack, and two countersunk screws at the ends of the lower bay. With only two screws a pull can crack the case. Keep it away from the stove and the sink, and outside a metal cupboard, which would block the radio.
8. Put in the button, then the HX711 board and the radio, and the antenna along the inside of the outer wall. The HX711 board lies on the small posts: fix it with foam tape that does not conduct. With the [circuit board](#circuit-board), that board takes the place of both. Lead the cable in from below and tie it inside. Finish all soldering before the battery goes in.

![The wall unit with its lid off](docs/images/wall_unit_open.png)

9. **The battery pack.** Fix the charger board and the contacts in the shell and the cover. **Check plus and minus with a meter before the cell is connected:** plugs on these cells are not all wired alike. If a plug has to be changed, cut and join one wire at a time, so that the bare ends cannot touch. Then put in the cell and close the cover with three screws.
10. With the meter, check that plus on the pack meets plus in the case. Put the lid on, then snap in the pack.
11. When the scale works, fix the stop screw with a drop of silicone, and glue the two round covers over the screws in the top.

**To take the pack out,** press the button at its end toward the pack and lift that end.

## Setting it up

Set up the [receiver](https://github.com/boodskap/lora-receiver) first. The scale gets its own card on the receiver's web page.

1. **Set the zero.** Put the scale where it will stay, with nothing on it. Hold the button until the light turns green, about 5 seconds, and let go. Two green blinks mean that it worked.
2. **Tell it a known weight.** On the card's settings, set *Weight of a full one* to what your packet weighs, such as 5000 g. Then press the button until its light comes on, so that the scale fetches the setting.
3. **Calibrate.** Lay the packet flat on the middle of the scale. Hold the button until the light turns green again, and let go. Four green blinks mean that it worked.
4. **Tell it about your container.** Set *Weight of the empty container* to its weight with the lid, and *Weight of a full one* to its weight when full. The scale can weigh the container for you: put it on, press the button, and read the weight on the card.
5. If you like, change *Refill when less than this is left* from 1000 g to what suits you. Press the button once more, so that the scale fetches everything.

Five red blinks mean that it did not work: something moved, a wire is loose, or the packet did not weigh what you set. The known weight has to be at least 1.5 kg. The light shines through the lid, above the radio. After any press, the light can take 2 seconds to come on.

**Check the stop screw once.** Put about as much on the scale as it will ever carry, up to 15 kg. If it reads too low, the stop screw touches too early: turn it back by a quarter of a turn.

After that there is nothing to do. A short press of the button makes the scale report at once. To start all over, empty the scale and hold the button for 15 seconds until the light turns red.

| Name | Meaning |
|---|---|
| `level_percent` | 100 for a full container |
| `refill` | True when less is left than you set |
| `days_left` | What is left divided by what you use in a day |
| `weight_kg` | All that stands on the scale, above its zero |
| `battery_mv`, `battery_low` | Its battery |

The first three are left out while no container stands on it. The scale reports every hour, which you can change (`period_s`). The days left start from 300 g a day and become your home's own figure over the first week or two.

## Using a LoRaWAN gateway

You need a gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Connect the scale by USB and open the Arduino IDE's Serial Monitor, with line ending "New Line". Type `show` to see its DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4. Then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
   Close the Serial Monitor, and it restarts and joins. `help` lists all commands.
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. Settings can be sent as JSON, such as `{"refill_g": 2000}` or `{"period_minutes": 120}`. `{"link": "receiver"}` moves it back to the home receiver.

## Battery life

Our estimate is **a year or more, and about two years at best** from one charge, with a reading every hour. It is worked out, not measured: about 0.4 mAh a day asleep, 0.4 mAh for the 24 reports, 0.1 mAh for the pack's own electronics, and about 1.2 mAh that the cell loses by itself, from about 1500 usable mAh. A weak radio link uses more. The receiver says when the pack needs charging.

## Limits and cautions

- **15 kg at most, with the container.** We set this limit during the design, and tested the printed parts for it by simulation: solid PETG at 40 °C, with the load on for 10 years. The factors were about 2.1 for the top and 2.2 for the base. For all 15 kg on one edge for a short time it was 2.3 for the top, and for the base we have only a rough estimate of about 2.2. The screws, the load cell, drops and knocks were not simulated. A poor print is weaker. Look at the plastic now and then, and replace it if you see a crack.
- **Do not stand on it,** and do not use it as a step.
- **It can tip.** Set the container down in the middle. The feet stand 160 mm apart, so a container that is wider than the scale, or tall and narrow, tips more easily than on the bare shelf. Use a firm, flat shelf that carries the weight, at a height where a falling container cannot hit someone, and out of reach of small children.
- **Do not pull or hang anything on the battery pack.** By simulation, its latch, tabs and slots hold a pull of 20 N (about 2 kg) with factors of 2.3 to 2.9, but a poor print can break at that load. Print one pack first and try the latch. Drops and wear of the latch were not simulated.
- **Not for direct contact with food.** Printed plastic has gaps that cannot be cleaned well. Keep food in its container. Wipe the scale with a damp cloth, and do not put it in water.
- **Keep the gap clear.** Flour, a cable or a wall that touches the top changes the reading. Leave a finger's width all around.
- **Accuracy.** We expect 20 to 50 g, but have not measured it. Load cells drift with temperature and under a constant load. If the empty scale no longer reads close to 0, set the zero again.
- It is not for medicine, for exact recipes or for selling by weight.
- **Battery.** Charge the pack where you can see it, on a hard surface, at room temperature, away from water, the stove and flour dust. Do not use a swollen, dented or unprotected cell. Do not carry a loose pack with keys or coins, because its contacts are live. Some of these charger boards do not charge from a USB-C to USB-C cable.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.

## Other sizes

- **Scale:** change `size` in [`top.part.txt`](hardware/source/top.part.txt), from 150 to 240 mm. The base, ribs and feet follow. Check the strength again for a larger one or a heavier load.
- **Load cell:** the same bar is sold for 5 and 10 kg, which reads small amounts better. Change `SCALE_COUNTS_PER_GRAM` in [`config.h`](firmware/pantry_scale/config.h) as written there. The bar's rating has to cover the container as well, with some to spare. It also needs its own check of the stop screw, because each rating bends by a different amount.
- **Program:** the settings and the numbers below them in `config.h` are all that differs between our scales. `container_math.h` and `load_cells.h` stay as they are.

## Packaging

![The open box from above, with the pantry scale and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 360 x 305 x 115 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** everything on real hardware. Start with the load cell's size and threads, the setting of the stop screw, the fit of the snap-out pack, the current while asleep, the radio range from inside a kitchen, and the drift over some weeks with a full container on it.

**What to improve**

- Mould the top and base, or press them from sheet metal, with food-grade materials and a surface without gaps.
- Use a load cell with a data sheet, and correct for temperature.
- Replace the stop screw that is set by hand with a stop that is right from the factory.
- Let one wall unit serve several scales, because a pantry has more than one container.
- Put everything on one board with its own certified radio module, in place of the XIAO, the LoRa board and the charger board, and use a rated connector in place of the magnetic contacts.
- Give each unit its own key at the factory. One shared `LINK_KEY` is only for a prototype.
- Add an update over the radio, and a test jig that sets the zero and calibrates each unit.
- Test for tipping, drops, spills, flour, cockroaches and thousands of times lifting the container.

**Standards and approvals to look at in India.** This is a list to start from, not legal advice.

- Radio: equipment type approval (ETA) from the Wireless Planning and Coordination wing, for the 865 to 868 MHz band.
- Weighing: the [Legal Metrology (Approval of Models) Rules, 2011](https://consumeraffairs.nic.in/organisation-and-units/division/legal-metrology/revised-procedure-for-model-approvals). Ask the department whether a household level indicator counts as a weighing instrument. This one must not be used to sell anything by weight.
- Battery: IS 16046 (IEC 62133) for the cell and pack, and UN 38.3 for sending it.
- Food contact: only if food can touch it, the rules of the FSSAI and the Indian Standards for plastics in contact with food.
- Electrical safety, electromagnetic compatibility, protection against water (IP rating), and the rules for electronic and battery waste.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/pantry_scale`](firmware/pantry_scale) | The program. `pantry_scale.ino`, `container_math.h` and `load_cells.h` are about the scale. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF, STEP and source files. [`pcb`](hardware/pcb) is the circuit board |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
