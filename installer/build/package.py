#!/usr/bin/env python3
"""Sammelt die PlatformIO-Build-Ergebnisse und erzeugt ESP-Web-Tools-Manifeste.

Aufruf: package.py <hanimat-quellordner> <ziel-repo-root> <version> <commit>
"""
import csv, json, shutil, sys, datetime
from pathlib import Path

src, root, version, commit = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3], sys.argv[4]
build = src / ".pio" / "build" / "esp32dev"
fw = Path.home() / ".platformio" / "packages" / "framework-arduinoespressif32"
out = root / "firmware" / version
out.mkdir(parents=True, exist_ok=True)

# Partitionstabelle lesen (Name aus platformio.ini, Standard min_spiffs.csv)
part_name = "min_spiffs.csv"
for line in (src / "platformio.ini").read_text().splitlines():
    if line.strip().startswith("board_build.partitions"):
        part_name = line.split("=", 1)[1].split(";")[0].strip()
part_csv = src / part_name
if not part_csv.exists():
    part_csv = fw / "tools" / "partitions" / part_name

fs_offset = app_offset = None
for row in csv.reader(l for l in part_csv.read_text().splitlines() if l.strip() and not l.startswith("#")):
    row = [c.strip() for c in row]
    if row[1] == "data" and row[2] in ("spiffs", "littlefs") and fs_offset is None:
        fs_offset = int(row[3], 0)
    if row[1] == "app" and app_offset is None:
        app_offset = int(row[3], 0)
assert fs_offset and app_offset, "Offsets nicht gefunden"

files = {
    "bootloader.bin": build / "bootloader.bin",
    "partitions.bin": build / "partitions.bin",
    "boot_app0.bin":  fw / "tools" / "partitions" / "boot_app0.bin",
    "firmware.bin":   build / "firmware.bin",
    "littlefs.bin":   build / "littlefs.bin",
}
for name, p in files.items():
    shutil.copy2(p, out / name)

base = [
    {"path": "bootloader.bin", "offset": 0x1000},
    {"path": "partitions.bin", "offset": 0x8000},
    {"path": "boot_app0.bin",  "offset": 0xE000},
    {"path": "firmware.bin",   "offset": app_offset},
]
def manifest(parts, erase):
    return {
        "name": "HANIMAT",
        "version": version,
        "new_install_prompt_erase": erase,
        "builds": [{"chipFamily": "ESP32", "parts": parts}],
    }
(out / "manifest-full.json").write_text(json.dumps(
    manifest(base + [{"path": "littlefs.bin", "offset": fs_offset}], True), indent=2))
(out / "manifest-firmware.json").write_text(json.dumps(manifest(base, False), indent=2))

# versions.json aktualisieren (neueste zuerst)
vfile = root / "firmware" / "versions.json"
data = json.loads(vfile.read_text()) if vfile.exists() else {"versions": []}
data["versions"] = [v for v in data["versions"] if v["version"] != version]
data["versions"].append({
    "version": version,
    "commit": commit,
    "built": datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M:%S"),
    "size": (out / "firmware.bin").stat().st_size,
})
import re
def key(v):
    # V1.5.3-mdns -> (1, 5, 3), danach Build-Datum: neuere Builds zuerst
    nums = [int(x) for x in re.findall(r"\d+", v["version"].split("-")[0])]
    return (nums, v.get("built", ""))
data["versions"].sort(key=key, reverse=True)
data["latest"] = data["versions"][0]["version"]  # hoechste Versionsnummer (bei Gleichstand neuester Build)
vfile.write_text(json.dumps(data, indent=2))
print(f"OK {version}: app@{hex(app_offset)} littlefs@{hex(fs_offset)} -> {out}")
