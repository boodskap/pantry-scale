"""Pantry scale board for the wall unit's case. x and y are the case's own (as in case.part.txt).
The push button's body is above the left end, so only flat parts may stand there."""
import os, pathlib, re, sys
import boardkit
from boardkit import Board, run

b = Board("pantry_scale", "Pantry scale board",
          outline=[(-32.4, 41.7), (-31.2, 41.7, .5), (-31.2, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 70.7), (-32.4, 70.7)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          texts=[(t, -29.4 + 2.5 * i, 69.7, {"size": 0.8}) for i, t in enumerate(("E+", "E-", "A-", "A+"))] + [("< LOAD CELL", -16.2, 69.7, {"size": 0.8}), ("+", -29.4, 50.8, {"size": 0.9}), ("-", -27.0, 50.8, {"size": 0.9})],
          notes=["Pins as in pantry_scale.ino: D0 push button to GND, D6 HX711 DOUT, D7 HX711 PD_SCK (HIGH = asleep).",
                 "The HX711 makes 1.25 V x (15k + 10k) / 10k = 3.1 V for the load cell, and switches it off while asleep.",
                 "Compare the HX711 circuit with the maker's data sheet before ordering."])
b.core(xiao=(4.5, 57.0), wio=(23.1, 57.0), rot=0, d0="BUTTON", d6="SCALE_DATA", d7="SCALE_CLOCK")
b.battery(plug=(-29.2, 48.0), fet=(19.6, 64.2), res=(24.4, 64.2))
b.radio_caps(c10u=(19.6, 60.4), c100n=(24.4, 60.4))
b.jst("J3", "XH", 2, "BUTTON", {1: "BUTTON", 2: "GND"}, (-15.8, 66.3), 0, None, "Push button")
B = "Load cell amplifier"
b.jst("J2", "XH", 4, "LOAD CELL", {1: "LOAD_PWR", 2: "GND", 3: "CELL_N", 4: "CELL_P"}, (-29.4, 66.3), 0, None, B)
b.add("U3", "Analog_ADC:HX711", "Package_SO:SOIC-16_3.9x9.9mm_P1.27mm", "HX711", {1: "+3V3", 2: "AMP_BASE", 3: "LOAD_PWR", 4: "AMP_FB", 5: "GND", 6: "AMP_REF", 7: "IN_N", 8: "IN_P",
      9: "GND", 10: "GND", 11: "SCALE_CLOCK", 12: "SCALE_DATA", 13: None, 14: "GND", 15: "GND", 16: "+3V3"}, (-28.2, 57.05), 180, "HX711", "24-bit converter for load cells, SOP-16", B)
b.add("Q2", "Transistor_BJT:SS8550", "Package_TO_SOT_SMD:SOT-23", "SS8550", {1: "AMP_BASE", 2: "+3V3", 3: "LOAD_PWR"}, (-21.2, 52.8), 0, "SS8550", "PNP transistor, SOT-23, pins 1 B, 2 E, 3 C", B)
b.res("R2", "15k", {1: "AMP_FB", 2: "LOAD_PWR"}, (-15.6, 55.9), 0, block=B)
b.res("R3", "10k", {1: "AMP_FB", 2: "GND"}, (-9.4, 55.9), 0, block=B)
b.cap("C5", "100nF", {1: "AMP_REF", 2: "GND"}, (-21.4, 56.1), 0, block=B)
b.cap("C6", "100nF", {1: "IN_N", 2: "IN_P"}, (-9.6, 60.2), 90, block=B)
b.cap("C3", "10uF", {1: "LOAD_PWR", 2: "GND"}, (-15.6, 50.2), 0, kind="X5R 10 V", block=B)
b.cap("C4", "100nF", {1: "LOAD_PWR", 2: "GND"}, (-15.6, 53.0), 0, block=B)
b.res("R4", "100", {1: "IN_N", 2: "CELL_N"}, (-15.6, 58.8), 0, block=B)
b.res("R5", "100", {1: "IN_P", 2: "CELL_P"}, (-15.6, 61.3), 0, block=B)
b.cap("C7", "100nF", {1: "+3V3", 2: "GND"}, (-21.8, 49.2), 0, block=B)
run(b)

if sys.argv[1] == "schematic":
    # The load cell's supply comes out of a transistor, which KiCad's check does not take for a supply.
    # A flag beside the ground's flag says that it is one.
    f = pathlib.Path(os.environ["BOARD_DIR"]) / "pantry_scale.kicad_sch"; t = f.read_text()
    i = t.index('(property "Reference" "#FLG01"'); i = t.rindex("(symbol (lib_id", 0, i)
    j = t.index("\n(wire", i); k = t.find("\n(symbol (lib_id", i + 5); j = min(j, k) if k > 0 else j
    flag = t[i:j]
    x, y = map(float, re.search(r"\(at ([\d.]+) ([\d.]+) 0\) \(unit", flag).groups()); ny = y + 20.32
    new = flag.replace("#FLG01", "#FLG02").replace(f"(at {x:.2f} {y:.2f}", f"(at {x:.2f} {ny:.2f}")
    new = re.sub(r'\(uuid "[^"]*"\)', f'(uuid "{boardkit.uid("pantry_scale#FLG02")}")', new, count=1)
    new += f'\n(label "LOAD_PWR" (at {x:.2f} {ny:.2f} 0) (effects (font (size 1.27 1.27)) (justify left bottom)) (uuid "{boardkit.uid("pantry_scaleflag2")}"))'
    f.write_text(t[:j] + "\n" + new + t[j:])
