"""Check BOM coverage, footprint mapping and documented connector/MCU nets."""
import csv
import os
from pathlib import Path
import subprocess
import tempfile
import xml.etree.ElementTree as ET

root = Path(__file__).resolve().parents[1]
kicad = os.environ.get("KICAD_CLI", "kicad-cli")
mac_cli = Path("/Applications/KiCad/KiCad.app/Contents/MacOS/kicad-cli")
if mac_cli.is_file() and kicad == "kicad-cli":
    kicad = str(mac_cli)

with tempfile.TemporaryDirectory() as tmp:
    netlist = Path(tmp) / "netlist.xml"
    subprocess.run([kicad, "sch", "export", "netlist", "--format", "kicadxml",
                    "-o", str(netlist), str(root / "hardware/Motion_Sense_RevG.kicad_sch")],
                   check=True, cwd=root)
    xml = ET.parse(netlist).getroot()

with (root / "hardware/BOM.csv").open(newline="", encoding="utf-8") as f:
    bom = {row["Reference"]: row for row in csv.DictReader(f)}
components = {c.attrib["ref"]: c.findtext("footprint") for c in xml.findall("./components/comp")}
assert all(ref in bom for ref in components), set(components) - set(bom)
for ref, footprint in components.items():
    assert bom[ref]["PCB footprint / interface"] == footprint, (ref, footprint)
print(f"PASS: all {len(components)} schematic component references have BOM entries and matching footprint identifiers.")
print("Supplementary BOM rows (not schematic symbols): " + ", ".join(sorted(set(bom) - set(components))))

nets = {(n.attrib["ref"], n.attrib["pin"]): net.attrib["name"].lstrip("/")
        for net in xml.findall("./nets/net") for n in net.findall("node")}

def match(ref, pin, value):
    actual = nets[(ref, str(pin))]
    if value == "NC":
        assert actual.startswith("unconnected-"), (ref, pin, actual, value)
    elif value == "AREF":
        assert actual == "Net-(U1-AREF)", (ref, pin, actual, value)
    else:
        assert actual == value, (ref, pin, actual, value)

with (root / "hardware/MCU_Pin_Assignments.csv").open(newline="", encoding="utf-8") as f:
    pins = list(csv.DictReader(f))
assert len(pins) == 28
for p in pins:
    match("U1", p["DIP physical pin"], p["Schematic net"])
print("PASS: 28 MCU pin-map entries match schematic nets (including NC and AREF).")

expected = {
    "J2": ["+5V", "OUT_TRIG", "OUT_ECHO", "GND"],
    "J3": ["+5V", "IN_TRIG", "IN_ECHO", "GND"],
    "J4": ["VBAT", "GND"],
    "U2": ["VBAT", "VUSB", "NC", "GND", "+5V", "VSYS", "NC"],
    "J1": ["MISO", "+5V", "SCK", "MOSI", "RESET", "GND"],
    "DS1": ["GND", "+5V", "Net-(DS1-VO)", "LCD_RS", "GND", "LCD_E", "NC", "NC", "NC", "NC", "LCD_D4", "LCD_D5", "LCD_D6", "LCD_D7", "Net-(DS1-A)", "GND"],
}
for ref, values in expected.items():
    for pin, expected_net in enumerate(values, 1):
        match(ref, pin, expected_net)
print("PASS: J2/J3 sensor, J4 battery, U2 power module, J1 ISP and DS1 LCD connector maps match schematic nets.")
print("Scope: digital source consistency only; no manufacturer part, footprint fit, power or physical test qualification.")
