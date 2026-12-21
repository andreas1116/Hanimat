# HANIMAT Web-Installer (inoffiziell)

Flasht die [HANIMAT](https://github.com/Zenutrix/Hanimat)-Firmware (ESP32) direkt im Browser –
ohne Software-Installation, ohne Kommandozeile. Basiert auf [ESP Web Tools](https://esphome.github.io/esp-web-tools/).

## Einrichten (einmalig)

1. Ist bereits im Fork `andreas1116/Hanimat` enthalten (Ordner `installer/`).
2. Repo → **Settings → Pages → Source: „GitHub Actions"**.
3. Repo → **Settings → Actions → General → Workflow permissions: „Read and write"**.
4. **Actions → „Web-Installer bauen & veröffentlichen“ → Run workflow** (optional mit Quelle `Zenutrix/Hanimat`).

Die Seite ist danach unter `https://<dein-name>.github.io/Hanimat/` erreichbar.
Der Workflow `.github/workflows/installer.yml` baut bei jedem Push auf `main` (und täglich) die Firmware aus diesem Repo
und legt sie unter `installer/firmware/<version>/` ab – ältere Versionen bleiben im Dropdown wählbar.

## GitHub-Pfad auf der Seite

Im Feld **GitHub-Projekt** kann jedes öffentliche Repo angegeben werden
(`besitzer/repo`, `besitzer/repo@branch` oder komplette URL). Gesucht wird:

1. `firmware/versions.json` (Format dieses Workflows), sonst
2. beliebige ESP-Web-Tools-`manifest*.json` im Repo.

Direktlink: `…/index.html?repo=besitzer/repo`. Ohne Angabe wird das Repo genommen, auf dessen
GitHub-Pages-Seite der Installer läuft.

> Das Original-Repo `Zenutrix/Hanimat` enthält nur Quellcode, keine `.bin`-Dateien – deshalb
> baut der Workflow die Firmware selbst.

## Build-Details

- `build/lv_conf.h`: Im Original-Repo fehlt `include/lv_conf.h` (per `.gitignore` ausgeschlossen).
  Diese Datei ist **nachgebaut** (16 Bit, Byte-Swap, Montserrat 10–32, Tick über `millis()`).
- Plattform wird auf `espressif32@^6` (Arduino-Core 2.x) gepinnt – der Code nutzt `ledcSetup()`,
  das es im Core 3.x nicht mehr gibt.
- Flash-Layout (`min_spiffs.csv`): Bootloader `0x1000`, Partitionen `0x8000`, boot_app0 `0xE000`,
  Firmware `0x10000`, LittleFS `0x3D0000`.
- Checkbox „Web-UI mitflashen" an → komplettes Löschen + alle Teile; aus → nur Firmware, Einstellungen bleiben.

## Lizenz

HANIMAT © Zenutrix, [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/) – nicht kommerziell,
mit Namensnennung. Die gebauten Binärdateien unterliegen derselben Lizenz.
