# Notizen zum Fork (offene Punkte)

Gesammelte Fehler/Ideen, die später – nach dem nächsten Release von
Zenutrix/Hanimat – geprüft und ggf. als Pull Request eingereicht werden.

## 1. SumUp: Leerzeichen in Merchant-ID / API-Key führen zu Fehler 403

- **Symptom:** Koppeln schlägt fehl, Solo zeigt „Code abgelaufen“, Log: `Pairing Error: 403`.
- **Ursache:** Leerzeichen vor der Merchant-ID (beim Einfügen mitkopiert).
- **Stelle:** `src/web_handlers.h`, Handler `/savesumup` – `server.arg(...)` wird ohne `trim()` gespeichert.
  Gleiches gilt für den Pairing-Code (`/pairsumup`).
- **Fix-Idee:** `apiKey`, `merchantId`, `readerId` und `code` mit `.trim()` bereinigen;
  bei Fehlern den Antworttext von SumUp mitloggen (aktuell nur der HTTP-Code).
- **Status:** gelöst durch korrekte Eingabe, Code noch nicht geändert.

## 2. Guthaben-Häkchen sind nach Stromausfall weg

- **Symptom:** „Automatischer Guthaben-Reset“ und „Inaktivitäts-Reset“ sind nach einem
  Stromausfall wieder deaktiviert (Uhrzeit 03:00 / 10 min = Standardwerte).
- **Code geprüft:** Speichern (`handleSaveTimingConfig` → `acrEnabled`, `idleCrEn`) und Laden
  (`setup()`, `main.cpp`) sind konsistent – im Normalfall bleibt der Wert erhalten.
- **Verdacht A:** Einstellungen nicht mit „Einstellungen Speichern“ (ganz unten auf der Seite) gespeichert.
- **Verdacht B:** NVS-Speicher voll (nur 20 KB, `min_spiffs.csv`). Dann schlagen `put…()` still fehl,
  der Wert gilt nur bis zum nächsten Neustart. Würde auch das „Entkoppeln“ von SumUp nach Stromausfall
  erklären. Rückgabewerte von `preferences.put…()` werden nirgends geprüft.
- **Abschätzung bei 24 Fächern:** ca. 7 Schlüssel je Fach (≈170 Einträge) + ≈90 globale Einträge
  + Verkaufslog-Blob `saleLogData` (50 × 32 B ≈ 52 Einträge, wird nach **jedem Kauf** komplett neu
  geschrieben und braucht dafür kurzzeitig doppelt Platz) + WLAN-Daten. Grob 350–400 von ≈500 nutzbaren
  Einträgen → knapp, Überlauf möglich, aber nicht sicher.
- **Test:** Häkchen setzen → Speichern → Seite neu laden (Häkchen da?) → ESP32 kurz stromlos
  machen → erneut prüfen. Danach Log nach „Guthaben-Reset aktiviert“ durchsuchen.
- **Fix-Idee:** Rückgabewert von `put…()` prüfen und Fehler loggen/im Web-UI anzeigen;
  freien NVS-Platz (`nvs_get_stats`) im Web-UI anzeigen.
- **Ergebnis Test 24.12.:** Nach Seite-Neuladen alles da, nach Stromlos-Machen Häkchen weg **und**
  SumUp-Merchant-ID wieder mit dem alten Leerzeichen (`merchants/ MXXXXXXX/…`, danach 401).
  → Neue Werte landen nur im RAM, NVS-Schreiben schlägt still fehl → **Verdacht B (NVS voll) bestätigt.**
  Firmware: original V1.5.3, 24 Fächer.
- **Workaround:** Einstellungen notieren → Werksreset (Reset-Knopf, `2`, `#`) → neu einrichten → erneut testen.
- **Werksreset durchgeführt (24.12.):** danach bleiben alle Einstellungen auch nach Stromausfall erhalten.
- **Status:** behoben per Werksreset. Beobachten, ob der NVS mit der Zeit wieder vollläuft
  (z. B. durch das nach jedem Kauf neu geschriebene Verkaufslog). Falls ja → Issue an Zenutrix.

## 3. SumUp-Fehlermeldungen im Log abgeschnitten

- **Symptom (24.12.):** `Checkout Start Fehler: 422 Resp: {"errors":{"detail":"The device` – Rest fehlt.
- **Ursache:** `MAX_LOG_LINE_LEN 100` (`src/main.cpp`) kürzt jede Logzeile, auch auf Serial.
- **Fix-Idee:** bei SumUp-Fehlern nur `errors.detail` aus dem JSON loggen (kurz genug) bzw. im Display
  anzeigen statt pauschal „API nicht erreichbar“.
- **Hinweis:** `checkReader` (200 OK) prüft nur, ob der Reader gekoppelt ist – **nicht**, ob er online ist.
  Online-Status wäre über `GET /v0.1/merchants/{mid}/readers/{rid}/status` abfragbar.
- **Beobachtung 24.12.:** Solo dauerhaft am USB-Ladegerät. Nach Solo-Neustart: 1. Versuch 19:33:26 noch 422,
  2. Versuch 9 s später OK (Zahlung SUCCESSFUL). Solo braucht offenbar einen Moment, um wieder mit der
  SumUp-Cloud verbunden zu sein.
- **Fix-Idee:** bei 422 („device offline/busy“) automatisch nach 5–10 s **einmal erneut** versuchen,
  Display-Text „Terminal nicht bereit – bitte erneut versuchen“ statt „API nicht erreichbar“.

## 4. Kundenfreundliche Display-Texte (Idee)

Grundsatz: Der Kunde am Automaten soll verstehen, **was er tun kann** – keine Technikbegriffe
(API, Relais, Board …). Technische Details gehören ins Log.

| Aktuell (Display) | Vorschlag |
|---|---|
| `SUMUP FEHLER` / `API nicht erreichbar` | `KARTENZAHLUNG` / `gerade nicht moeglich` – bei 422 vorher automatisch 1× erneut versuchen |
| `SUMUP` / `Deaktiviert` | `KARTENZAHLUNG` / `nicht verfuegbar` |
| `RELAIS FEHLER` / `Board offline` | `STOERUNG` / `Bitte Betreiber informieren` |
| `RELAIS FEHLER` / `Kauf abgebrochen` | `STOERUNG` / `Kauf abgebrochen` |
| `MIN. KARTE` / `ab 1.00 EUR` | `KARTE ERST` / `ab 1.00 EUR` |

**Zahlungsaufforderung zeigt „SYSTEM UPDATE“ (Foto 24.12.):**
- Ursache: `src/payment.h` (~Z. 315) nutzt für die Kartenzahlung `displayOTAMessageTFT(...)`, also den
  Update-Bildschirm. Dessen Überschrift ist fest „SYSTEM UPDATE“ (`src/display.h`, `_initOtaScr`).
- Fix-Idee: Überschrift als Variable (z. B. `ota_title`) mit eigenem Parameter, oder eigener
  Zahlungs-Bildschirm mit Titel „KARTENZAHLUNG“, groß „1.00 EUR“, darunter
  „Bitte Karte an das Terminal halten“.
- Zusätzlich: 3. Zeile („Bitte am Terminal folgen…“) ist klein und in Trennlinien-Farbe (`C_DIVIDER`)
  → kaum lesbar; besser normale Textfarbe und mittlere Schrift.

Stellen: `displayErrorMessage(...)` in `src/*.h` / `src/main.cpp`.
Hinweis: Display-Schrift (Montserrat) hat keine Umlaute → `ae/oe/ue` verwenden.

## 5. Live-Log springt alle 3 s nach unten – nicht lesbar/kopierbar

- **Ursache:** `data/app.js`, `loadLogs()`: alle 3 s wird der komplette Text ersetzt
  (`textContent = t`) und `scrollTop = scrollHeight` gesetzt. Das wirft die Scroll-Position und
  jede Textmarkierung weg. Betrifft Live-Log und Ereignis-Log.
- **Fix-Idee:**
  - nur nach unten scrollen, wenn man vorher schon ganz unten war;
  - Text nicht ersetzen, wenn er sich nicht geändert hat oder gerade etwas markiert ist;
  - Button „Pause“ und „Kopieren“ (Clipboard) am Log.
- **Workaround heute (getestet 24.12.):** im selben Browser und **unter derselben Adresse wie beim Login**
  (Cookie gilt nur für diese) `/logdata` bzw. `/eventlogdata` anhängen, z. B.
  `http://hanimat-esp32/logdata` – reiner Text ohne Auto-Aktualisierung. Andere Adresse → „Not authorized.“
- **Hinweis:** `hanimat-esp32` ist ein im Router vergebener Name. Die mDNS-Fork-Firmware meldet sich
  als `hanimat` → nach Umstieg ggf. Router-Name prüfen bzw. `http://hanimat.local` nutzen.
