# Notizen – Beobachtungen aus dem Betrieb

Fork-Stand: **V1.6.2-alv** = V1.6.2 von Zenutrix/Hanimat + eigene Erweiterungen + Web-Installer (`installer/`).

Inhalt: eigene Erweiterungen · Fork & Installer · in V1.6.2 behobene Punkte · Update-Fehler V1.5.3 · Scheinprüfer-Einstellung.

## Versionsverlauf (eigene Builds)

Firmware- und WebIF-Nummer zählen getrennt – das WebIF bekommt nur eine neue Nummer, wenn sich `data/` ändert.
Jede Version steht im Installer in der Auswahlliste und unter `installer/firmware/<Version>/`.

| Firmware | WebIF | Datum | Änderung | Upload nötig |
|---|---|---|---|---|
| V1.6.2-alv | V1.6.2-alv1 | 31.12. | Einstellungen sichern, Anzeigedauer getrennt | beide |
| V1.6.2-alv | V1.6.2-alv2 | 01.01. | Dateiname mit Zeitstempel | littlefs |
| V1.6.2-alv | V1.6.2-alv3 | 01.01. | WebIF-Versionsanzeige, Häkchen | beide |
| V1.6.2-alv | – | 01.01. | SumUp-Gutschrift-Journal (`> 0`) | firmware |
| **V1.6.2-alv2** | – | 01.01. | SumUp stabiler: Statusabfrage 10 statt 25 Buchungen, Lesen mit Pausen und Zeitlimit (kein Watchdog-Absturz), TLS-Handshake 15 s, kein Status-Ping während Kartenzahlung | firmware |
| **V1.6.2-alv3** | – | 01.01. | Kartenzahlung schneller erkannt: offen gehaltene Verbindung (kein TLS-Handshake je Abfrage), Abfrage jede Sekunde, 5 Buchungen; Anzeige erst „Terminal wird vorbereitet ...“, dann „Jetzt Karte oder Handy ans Terminal halten“ | firmware |
| **V1.6.2-alv4** | – | 01.01. | Verbindung zu SumUp schon bei der Fachwahl aufbauen (Terminal-Status abfragen, 45 s offen halten); Checkout über diese Verbindung, bei toter Verbindung sofort neu; Telegram/Status-Ping warten solange | firmware |
| **V1.6.2-alv5** | – | 01.01. | System-Log übersteht Absturz/Watchdog/Software-Neustart (im .noinit-RAM, kein Mehrverbrauch); nach einem Absturz wird es in `/crashlog.txt` gesichert, abrufbar unter `http://hanimat.local/crashlog` | firmware |
| **V1.6.2-alv6** | – | 02.01. | Vorwärmen: Namensauflösung und Verbindung einzeln gemessen, bei Fehler genaue Ursache + WLAN-Stärke + Speicher im Log, ein 2. Versuch | firmware |
| **V1.6.2-alv7** | – | 02.01. | Speicher-Diagnose: vor Vorwärmen, Telegram-Versand und Status-Ping steht der nutzbare RAM im Log (zeigt im Absturz-Log, was zuletzt lief); Heap-Zeile mit „8-Bit“-RAM | firmware |
| **V1.6.2-alv8** | – | 02.01. | Wegmarken: Hauptschleife und Netz-Task merken laufend, wo sie gerade sind; nach einem Absturz steht im Ereignis-Log „Absturz-Analyse: …“ (wer wo hing) | firmware |
| **V1.6.2-alv9** | – | 02.01. | SumUp-Verbindung nach der Zahlung sofort schließen (nicht erst nach 45 s); Web-Interface stellt Anfragen zurück, solange der Speicher während SumUp knapp ist (unter 30 KB) – verhindert den Watchdog-Absturz | firmware |
| **V1.6.2-alv10** | – | 02.01. | Web-Interface wartet, solange ein SumUp-Auftrag läuft (Verbindungsaufbau/Abfrage); kein sofortiger 2. Vorwärm-Versuch mehr | firmware |
| **V1.6.2-alv11** | – | 02.01. | Vorwärmen auch direkt nach einer Zahlung wieder möglich; vorgewärmte Verbindung wird geschlossen, sobald kein Fach mehr gewählt ist (Abbruch mit * / Zeitablauf) – das Web-Interface wartet dann nicht mehr bis zu 45 s | firmware |

Ab V1.6.2-alv2 bekommt jede Firmware-Änderung eine eigene Nummer (alv3, alv4 …).

**Test alv3 (01.01. 20:54):** 3 Kartenzahlungen mit Telegram, alle ok, keine Fehler. Checkout-Start 3–7 s (SumUp),
Checkout → SUCCESSFUL 7 s inkl. Karte hinhalten. Abfrage sieht die Buchung schon als PENDING und 3 s später
SUCCESSFUL → der Automat reagiert jetzt innerhalb ~1 s; die restliche Zeit liegt bei Terminal/SumUp/Bank.
Heap-Minimum 44 KB (vorher 37 KB). → Alltagstest.

**Test alv4 (01.01. 21:54):** Checkout über vorgewärmte Verbindung: Kartentaste → „Checkout gestartet“ 0–1 s
(vorher 3–7 s), Kartentaste → Fach offen 5–6 s. Vorwärmen 312 ms, Solo meldet „ONLINE, IDLE“.
Offen: 1× „ABSTURZ Task-WDT“ um ca. 21:47–21:48, ohne Zahlung, ca. 1,5 min nach Auffüllen/Kassenstand im WebIF.
Ursache unbekannt (System-Log geht beim Neustart verloren) – beobachten.

**Befund alv6 (02.01. 18:02–18:05):** Vorwärmen scheitert mit „BIGNUM - Memory allocation failed“
→ beim Aufbau der verschlüsselten Verbindung fehlt Arbeitsspeicher (obwohl ca. 100 KB „frei“ angezeigt).
Das ist vermutlich auch die Ursache der früheren `HTTP -1`. Danach 1× Absturz (Task-WDT) ca. 30 s nach
der Zahlung, ohne Log-Zeile davor → alv7 schreibt vor jeder Verbindung den Speicherstand ins Log.

**Test alv11 (02.01. 20:14–20:17):** kein Absturz, kein BIGNUM. Abbruch mit * → Verbindung wird geschlossen
(„keine Auswahl mehr“). Vorwärmen auch direkt nach einer Zahlung. Kartentaste → Fach offen 8–9 s
(Kunde drückte die Kartentaste 1 s nach der Fachwahl, Vorwärmen dauert 3–3,5 s). 1× `HTTP -1` bei der
Terminal-Abfrage beim Vorwärmen, ohne Folgen. → **Kandidat für den Alltagstest.**

**Test alv10 (02.01. 20:00–20:04):** kein Absturz, kein BIGNUM, kein `HTTP -1`. Kartentaste → Fach offen
5–8 s. Auffällig: nach Abbruch mit * blieb die Verbindung 45 s offen, Web-Interface wartete so lange;
Fach 23 direkt nach einer Zahlung ohne Vorwärmen (20-s-Sperre). → alv11.

**Test alv9 (02.01. 19:23–19:26):** kein Absturz, Web-Schutz greift (RAM während SumUp 17–25 KB),
Verbindung nach Zahlung geschlossen → RAM wieder 60–65 KB. Aber: Fach 5 bezahlt, Fach erst nach ca. 20 s offen
(1 Abfrage ohne Antwort `HTTP -11`, Neuaufbau bei 21 KB RAM dauerte 15 s). Vorwärmen scheiterte 1× mit BIGNUM,
während der Browser gleichzeitig Daten abfragte → `HTTP -1` = Speichermangel beim Verbindungsaufbau. → alv10.

**Ursache der Abstürze gefunden (alv8, 02.01. 19:11):** „Absturz-Analyse: Loop „Web-Interface“ vor 29854 ms,
Netz „wartet““ → nicht SumUp hing, sondern das **Web-Interface**. Nach zwei Zahlungen war die Verbindung zu
SumUp noch offen, nutzbarer Speicher nur **25 KB**. Eine Antwort ans Web-Interface (Browser war offen) konnte
nicht gesendet werden; jeder Sendeversuch wartet bis 10 s → Hauptschleife 30 s blockiert → Watchdog-Neustart.
Passt auch zu den früheren Abstürzen (Web-Interface war jedes Mal offen). → alv9.

**Befund alv7 (02.01. 18:51–18:54):** 2 Abstürze kurz hintereinander.
1) Vorwärmen: 1. Versuch „BIGNUM - Memory allocation failed“ bei 67 KB nutzbarem RAM (größter Block 33 KB),
   2. Versuch ok. Danach nutzbarer RAM 13 KB weniger als vorher. Absturz ca. 60 s später, ohne Zahlung und
   ohne Telegram/Ping davor – die offene Verbindung wurde gerade geschlossen.
2) Nach dem Neustart: Telegram 8 s Sendefehler, Status-Ping fehlgeschlagen, Telegram 2. Versuch → Absturz.
→ Alle Abstürze hängen mit verschlüsselten Verbindungen bei knappem Speicher zusammen. alv8 zeigt, wo es hängt.

**Vergleich am 02.01.** – gleicher Automat, gleicher Platz, gleiches WLAN, nur die Firmware getauscht.
Gemessen: Kartentaste gedrückt → Fach öffnet.

*Version V1.6.2-alv5 (meine aktuelle):*
- Verhalten am Automaten: Fach öffnet **5 bis 10 Sekunden** nach der Kartentaste
  (Karte hinhalten eingerechnet). Das Fach geht ca. 1 Sekunde nach der Bestätigung am Solo auf.
- Fehler: keine. Einzige Auffälligkeit: nach langer Ruhe klappt das Vorwärmen der Verbindung
  manchmal nicht – dann dauert es ca. 4 Sekunden länger, die Zahlung läuft trotzdem normal.

*Version V1.6.2-alv (SumUp-Teil genau wie bei Thomas' V1.6.2):*
- Verhalten am Automaten: Fach öffnet erst nach **26 Sekunden** bzw. **61 Sekunden**.
  Beim zweiten Test war die Karte um 17:08:30 bestätigt, das Fach ging erst um 17:09:27 auf.
  Der Kunde steht fast eine Minute vor dem geschlossenen Fach, obwohl er schon bezahlt hat.
- Fehler: die Nachfrage „ist bezahlt?“ bei SumUp scheitert immer wieder
  (4× bzw. 9× hintereinander, Meldungen `HTTP -1` und `IncompleteInput`).
  Früher kam es dabei auch zum Watchdog-Absturz (Neustart des Automaten).

*Schlussfolgerung:*
- Das Problem liegt in der Firmware V1.6.2 (Nachfrage bei SumUp), **nicht** am WLAN oder am Standort.
- Meine Änderungen (alv2 bis alv5) beheben es: 5–10 statt 26–61 Sekunden, keine Fehler.
- Diese Korrektur ist die wichtigste für den Pull Request an Thomas – alle mit V1.6.2 und
  Kartenzahlung können das gleiche Problem haben (Kunde glaubt, es ging nicht, und zahlt evtl. doppelt).

## Eigene Erweiterungen (V1.6.2-alv)

Stand 01.01.2027 – am Automaten getestet: Sichern, lesbarer Teil, Dateiname mit Zeitstempel.
Branch `feature/alv-backup-schlosszeit`, in `main` zusammengeführt.

### 1. Einstellungen sichern / wiederherstellen (Seite „Update“)

- **Herunterladen:** Datei `hanimat-einstellungen-<name>-JJJJMMTTHHMM.json` (Zeitstempel = PC-Uhr).
- **Haken „Zugangsdaten mitsichern“** (vorab an): Admin-Passwort, SumUp-API-Key, Telegram-Token, WLAN-Passwort,
  Service-PIN, WireGuard-Schlüssel. Ohne Haken fehlen diese in der Datei.
- **Nie gesichert:** Guthaben, Kassenstand, Update-Stand (`fwVerNvs`, `fsFwVer`), Absturzzähler, interne Marker.
- **Bewusst mitgesichert** (liegen im selben Speicher): Gesamtumsatz (`totalRev`) und Verkaufszähler je Fach
  (im Fach-Block `slotData`). Beim Wiederherstellen einer älteren Datei gehen sie auf deren Stand zurück.
  Sonst keine Statistik- oder Logdaten.
- **Aufbau der Datei:**
  - `lesbar` – nur zur Ansicht: Münz-/Schein-Impulse in €, Fächer (Preis, voll, gesperrt, Abholfach), Geldfach,
    alle Einstellungen mit Einheit.
  - `nvs` – daraus wird wiederhergestellt: alle Einträge des NVS-Namensraums `hanimat` als `"key": ["typ", wert]`
    (Blobs als Hex). Nie gespeicherte Standardwerte (z. B. `coinPulses`, `billPulses`, Telegram) werden mit ihrem
    aktiven Wert ergänzt → nach dem Wiederherstellen ist alles wie beim Sichern.
- **Wiederherstellen:** Datei wählen → Rückfrage (Name, Version der Sicherung) → Werte schreiben → Neustart.
  Beim Start prüft `loadSettings()` wie immer alle Werte; ungültige werden durch Standardwerte ersetzt.
  Gesperrt während Kauf, Kartenzahlung und Update.
- **Technik:** `src/backup.cpp`, `src/backup.h`; Routen `GET /api/backup[?secrets=1]`,
  `POST /api/restore` (JSON im Body) in `src/web.cpp`; Oberfläche in `data/index.html`, `data/app.js`
  (`backupDownload()`, `backupRestore()`).

### 2. Schloss-Öffnungszeit getrennt von der Anzeige (Seite „Zeiten“)

- **Relais Ausgabezeit** (`disp_time`): wie lange das Relais (Schloss/Motor) Strom bekommt. Bereich 500–30000 ms.
- **Anzeigedauer Ausgabe** (neu, `disp_show_time`, NVS `dispShowTime`): wie lange „Fach offen“ mit Balken
  auf dem Display steht. Bereich 1000–30000 ms, Standard 5000 ms. Ist sie kürzer als die Relaiszeit, gilt die Relaiszeit.
- Ablauf: Relais aus nach der Relaiszeit (`relayReleased`), Ausgabe-Bildschirm endet nach
  `dispenseShowTimeMs()` = max(Anzeigedauer, Relaiszeit). Der Fortschrittsbalken läuft über die Anzeigedauer.
- Service-Menü, Geldfach öffnen und Relais-Test nutzen weiter nur die Relaiszeit.
- **Technik:** `src/config.h` (Bereich, Feld `relayReleased`), `src/state.*` (`DISPENSE_DISPLAY_TIME`,
  `dispenseShowTimeMs()`), `src/settings.cpp` (Tabellenzeile), `src/payment.cpp` (Ablauf),
  `src/display.cpp` (Balken), `data/index.html`, `data/app.js`.
- Eingestellt am Automaten: Relaiszeit 500 ms, Anzeigedauer 5000 ms.

### 3. Korrekturen (auch für das Original sinnvoll)

- **WebIF-Versionsanzeige:** Nach Neuflashen des WebIF bei gleicher Firmware-Version zeigte die Update-Seite den
  alten WebIF-Stand (wird nur bei geänderter Firmware-Version neu gelesen). Jetzt wird `/fs_version.txt` bei jedem
  Start mit dem gespeicherten Stand verglichen (`src/settings.cpp`, `loadSettings()`).
- **Häkchen „Zugangsdaten mitsichern“** im üblichen `check-row`-Stil ausgerichtet.

- **SumUp-Gutschrift-Journal** (Fehler in V1.6.2): `payment.cpp` prüfte `putBytes(...) == sizeof(j)`,
  `CheckedPreferences` liefert aber 1/0 → bei jeder Kartenzahlung „FEHLER - Gutschrift konnte nicht im NVS
  vorgemerkt werden“, Journal wurde geschrieben, aber nie gelöscht → nach Neustart mögliche doppelte Gutschrift
  der letzten Kartenzahlung (wenn das Guthaben gerade dem Stand davor entspricht). Fix: `> 0`.
  Status: getestet 01.01. – keine Fehlermeldung mehr; PR an Thomas vorbereiten.

- **SumUp-Statusabfrage** (V1.6.2-alv2): Nach Umstieg 1.5.3 → 1.6.2 bei gutem WLAN `HTTP -1`,
  `JSON-Fehler (IncompleteInput)` und Watchdog-Neustarts (auch Serie nach Neustart durch Nachkontrolle).
  Unterschiede zu V1.5.3: 25 statt 5 Buchungen, Auswerten direkt aus dem HTTP/1.0-Stream, Handshake-Limit 8 s,
  Abfrage im eigenen Task parallel zu Telegram/Status-Ping. `Stream::timedRead()` wartet ohne Pause →
  Idle-Task Kern 0 verhungert → Task-WDT (30 s). Änderung: `PatientReader` (Warten mit `vTaskDelay`,
  max. 8 s ohne Daten, 15 s gesamt), `HISTORY_LIMIT` 10, Handshake 15 s, Status-Ping nicht während Kartenzahlung.
  **Test 01.01. abends:** 4 Zahlungen ohne Telegram, 3 Zahlungen mit Telegram – alle erfolgreich (6–12 s),
  kein Absturz. Einmal `HTTP -1`, nächste Abfrage 5 s später erfolgreich. Heap-Minimum ca. 37 KB (knapp).
  Weiter im Alltag beobachten; danach PR an Thomas.

### 4. Version

- Firmware `V1.6.2-alv`, WebIF `V1.6.2-alv3`.
- Bindestrich nötig: `V1.6.2alv` kann `parseVersionParts()` nicht lesen → Online-Update würde V1.6.2
  als „neuer“ anbieten und die eigene Version überschreiben. Mit `-alv` gleichrangig zu V1.6.2;
  angeboten wird erst V1.6.3. **Achtung:** Ein Online-Update auf V1.6.3 von Thomas entfernt die eigenen
  Erweiterungen – vorher Fork aktualisieren und neu bauen.

## Fork & Installer – was gemacht wurde

- **Fork-Stand:** Quellcode von Zenutrix/Hanimat V1.6.2 (`bafb3c4`) vollständig übernommen (als Merge, damit
  künftige Releases leichter einfließen). Die frühere eigene mDNS-Version (V1.5.3-mdns) ist ersetzt,
  V1.6.2 bringt `hanimat.local` selbst mit; alter Stand im Branch `feature/mdns-hanimat-local`.
- **Web-Installer** https://andreas1116.github.io/Hanimat/ (Ordner `installer/`, Workflow
  `.github/workflows/installer.yml`): baut bei jedem Push auf `main`, täglich und per Hand; Version wird ab V1.6.x
  aus `src/config.h` gelesen; „Aktuell“ = höchste Versionsnummer, bei Gleichstand der neueste Build.
  Verfügbar: V1.6.2-alv, V1.6.2 (original), V1.5.3-mdns.
- **Vorsicht beim Flashen:** „Gerät löschen?“ mit **Nein** beantworten, sonst sind alle Einstellungen weg
  (ist am 31.12. passiert → jetzt per Sicherungsdatei abgesichert).

## Offene Ideen

- **Pull Requests an Zenutrix/Hanimat eingereicht** (alle drei, Basis V1.6.2, je nur `src/`/`data/`):
  1. Einstellungen sichern/wiederherstellen – Branch `pr/einstellungen-sichern`
  2. Anzeigedauer getrennt von der Relaiszeit – Branch `pr/anzeigedauer-ausgabe` (#11)
  3. WebIF-Version nach Neuflashen – Branch `pr/webif-version-erkennen`
  Links/Status: `PULL-REQUESTS.md`. Änderungswünsche von Thomas im jeweiligen Branch umsetzen.
  Grundsatz: keine fork-spezifischen Optionen (z. B. eigene Update-Quelle), damit alles weitergegeben werden kann.

## In V1.6.2 behoben (Abgleich 31.12.)

Die folgenden, mit V1.5.3 gesammelten Punkte sind in V1.6.2 umgesetzt:

| # | Punkt (V1.5.3) | Umsetzung in V1.6.2 |
|---|---|---|
| 1 | NVS voll, Schreibfehler unbemerkt | Schreibfehler werden gezählt (`nvsWriteErrorCount`, `src/settings.cpp`) |
| 2 | SumUp: Leerzeichen in Merchant-ID → 403 | Textfelder und Pairing-Code werden mit `trim()` bereinigt (`src/web.cpp`) |
| 3 | SumUp 422 „device offline“, Meldung abgeschnitten | Automatischer 2. Versuch bei 422, `detail` wird ausgewertet (`src/payment.cpp`) |
| 4 | Kartenzahlung zeigt „SYSTEM UPDATE“ | Eigener Kartenzahlungs-Bildschirm (`src/display.cpp`) |
| 5 | Live-Log springt nach unten | Scroll-Position bleibt erhalten (`data/app.js`); `/logdata` mit `charset=UTF-8` |
| 6 | Weiße Seite nach jeder Aktion | Formulare per `fetch()` (`data/app.js`) |
| 7 | Überzahlung bei Guthaben-Obergrenze | Scheinprüfer wird gesperrt, wenn der größte Schein nicht mehr passt (`src/payment.cpp`) |
| – | Name statt IP | `hanimat.local` |
| – | Auffüllen ohne Web-Interface | Service-Menü am Automaten |

Am Gerät noch zu prüfen: Display-Texte für Kunden, Service-Menü-Bedienung.

## Online-Update von V1.5.3 bricht ab

- **Symptom:** „UPDATE FEHLER – Unvollstaendig (81408/131072)“ beim Web-UI (LittleFS).
- **Ursache:** Download-Schleife in V1.5.3 (`while (fsHttp.connected() && …)`) endet, wenn der Server die
  Verbindung schließt, obwohl noch Daten im Puffer sind. In V1.6.2 behoben (`|| stream->available()`),
  hilft aber erst nach dem Umstieg.
- **Abhilfe:** V1.6.2 einmal per USB flashen (Web-Installer).

## Webinstaller hanimat.at: „Failed to fetch“ ohne www (gemeldet an Thomas)

- **Symptom:** https://hanimat.at/installer/index.html → „Installation failed – Failed to fetch“
  (Chrome, mehrere ESP32, gleiches Kabel).
- **Gegenprobe:** https://www.hanimat.at/installer/index.html (mit www) funktioniert; der eigene Installer
  (GitHub Pages) ebenfalls. → Ursache liegt an der Seite, nicht an Hardware/Treiber.
- **Vermutung:** Firmware-Dateien liegen unter `www.hanimat.at`; von der Seite ohne www blockiert der Browser
  den Download (CORS).
- **Lösungsvorschläge:** `hanimat.at` → `www.hanimat.at` weiterleiten, relative Pfade im Manifest, oder Header
  `Access-Control-Allow-Origin` setzen.
- **Bis dahin:** Installer immer mit www öffnen. **Achtung:** Der offizielle Installer löscht den ESP32
  vollständig (alle Einstellungen) → vorher Sicherung herunterladen.

## Bestätigte Scheinprüfer-Einstellung (TB77, Euro)

- DIP 1: SW1–3 = OFF/ON/OFF → **3 Impulse pro 5 €** (5/10/20 € = 3/6/12), SW9 OFF (keine 50 €).
- Mapping: 3 = 5 €, 6 = 10 €, 12 = 20 €. Scheingruppen-Timeout **500 ms**. Getestet 24.12.: alle Scheine korrekt.
- `billValues[17]` → max. 16 Impulse; 50 € nur bei 1 Impuls pro 5 € möglich.
