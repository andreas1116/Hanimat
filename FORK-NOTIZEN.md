# Notizen – Beobachtungen aus dem Betrieb (V1.5.3)

Setup: original V1.5.3, 24 Fächer, SumUp Solo (Cloud API, dauerhaft am USB-Netzteil).

## 1. Einstellungen gehen nach Stromausfall verloren (NVS voll)

- **Symptom:** Nach Stromausfall/Neustart sind Änderungen weg (z. B. Guthaben-Reset-Häkchen, SumUp-Daten);
  bis dahin funktionierte alles. Alte Werte kamen zurück.
- **Ursache:** NVS voll (20 KB, `min_spiffs.csv`). `preferences.put…()` schlägt still fehl, der Wert gilt nur im RAM.
  Rückgabewerte werden nirgends geprüft.
- **Abhilfe:** Werksreset – danach bleiben Einstellungen erhalten.
- **Idee:** Rückgabewerte prüfen und loggen; freien NVS-Platz (`nvs_get_stats`) im Web-UI anzeigen.
  Beim Verkleinern der Fächeranzahl Schlüssel überzähliger Fächer löschen (passiert derzeit nicht).
  Verkaufslog-Blob (`saleLogData`, ~1,6 KB) wird nach jedem Kauf neu geschrieben.

## 2. SumUp: Leerzeichen in Eingaben → 403

- **Symptom:** Koppeln schlägt fehl (`Pairing Error: 403`), Solo meldet „Code abgelaufen“.
- **Ursache:** Leerzeichen vor der Merchant-ID; `/savesumup` speichert `server.arg()` ohne `trim()`.
- **Idee:** API-Key, Merchant-ID, Reader-ID und Pairing-Code mit `trim()` bereinigen.

## 3. SumUp: 422 „device offline“, Meldungen abgeschnitten

- **Symptom:** `Checkout Start Fehler: 422 … "The device` – Text endet dort (`MAX_LOG_LINE_LEN 100`).
  Solo-Neustart half; erster Versuch danach schlug noch fehl, zweiter 9 s später klappte.
- **Hinweis:** „Reader prüfen“ (200 OK) prüft nur die Kopplung, nicht ob das Solo online ist
  (`GET …/readers/{id}/status`).
- **Idee:** bei 422 automatisch einmal nach 5–10 s wiederholen; nur `errors.detail` loggen.

## 4. Display-Texte für Kunden

- **Zahlung zeigt „SYSTEM UPDATE“:** `src/payment.h` nutzt `displayOTAMessageTFT()`, dessen Titel fest ist
  (`_initOtaScr` in `src/display.h`). 3. Zeile („Bitte am Terminal folgen…“) in `C_DIVIDER` kaum lesbar.
  → eigener Bildschirm: „KARTENZAHLUNG“, Betrag groß, „Bitte Karte an das Terminal halten“.
- **Technische Texte vermeiden:**

| Aktuell | Vorschlag |
|---|---|
| SUMUP FEHLER / API nicht erreichbar | KARTENZAHLUNG / gerade nicht moeglich |
| SUMUP / Deaktiviert | KARTENZAHLUNG / nicht verfuegbar |
| RELAIS FEHLER / Board offline | STOERUNG / Bitte Betreiber informieren |

- Display-Schrift ohne Umlaute → „Bitte wählen!“ prüfen, `ae/oe/ue` verwenden.

## 5. Live-Log springt alle 3 s nach unten

- **Ursache:** `loadLogs()` in `data/app.js` ersetzt den Text und setzt `scrollTop = scrollHeight`;
  Scroll-Position und Markierung gehen verloren.
- **Abhilfe:** `/logdata` bzw. `/eventlogdata` direkt aufrufen – unter derselben Adresse wie beim Login
  (Session-Cookie), sonst „Not authorized.“
- **Idee:** nur scrollen, wenn schon unten; bei Markierung nicht ersetzen; Buttons „Pause“/„Kopieren“.
- **Umlaute kaputt** beim direkten Aufruf (`Ã¼bernommen` statt `übernommen`): `/logdata` und
  `/eventlogdata` senden `text/plain` ohne Zeichensatz → `text/plain; charset=utf-8` verwenden.

## 6. Web-UI: nach jeder Aktion weiße Seite, danach Sprung zum Seitenanfang

- **Symptom:** Klick auf z. B. Relais-Test → weiße Seite „Relais Fach 1 ausgeloest.“ → nach 2 s komplett
  neu geladen, Dashboard oben, Daten kurz leer („Lade Daten…“).
- **Ursache:** Formulare werden klassisch abgeschickt; der ESP antwortet mit Text + `<meta refresh>`
  (27×) oder `302` (17×) in `src/web_handlers.h`. Danach lädt der Browser `index.html` (~54 KB),
  `app.js`, `style.css` und alle Daten neu.
- **Idee (nur Web-UI, ESP-Code bleibt):** in `data/app.js` einen zentralen `submit`-Handler: Formular per
  `fetch()` senden, Antworttext als kleine Meldung (Toast) einblenden, nur die Daten der aktuellen Seite
  neu laden. Seite, Scroll-Position und Eingabefelder bleiben. Entlastet den ESP sogar, weil das
  Neuladen der ganzen Seite entfällt. Bestehendes `data-confirm` einbeziehen.
- **Ausnahmen (normal absenden):** Login/Logout, Datei-Upload (`/ota-upload`), alles mit Neustart
  (`/setwifi`, `/setstaticip`, Neustart, Werksreset).

## 7. Guthaben-Obergrenze: Überzahlung wird einbehalten

- **Symptom:** Guthaben 90 €, Obergrenze 100 €, 20-€-Schein eingeworfen → Schein eingezogen,
  Guthaben auf 100 € gedeckelt („SICHERHEIT: … wurde gedeckelt!“). 10 € gehen dem Kunden verloren.
- **Ursache:** `enforceCreditCap()` (`src/main.cpp`) kürzt nur nachträglich. Der Scheinprüfer wird nicht
  gesperrt, wenn der nächste Schein die Grenze überschreiten würde (`BILL_INHIBIT_PIN` nur bei Pulsfolge/
  Kauf/Deaktivierung).
- **Idee:** Scheinprüfer sperren, sobald `creditCents + größter angenommener Schein > maxCreditCents`
  (Scheinwert aus `billValues` ermitteln); Hinweis am Display „Max. Guthaben erreicht“.
  Analog für Münzen, falls der Münzprüfer eine Sperrleitung hat.
- **Abhilfe:** Obergrenze großzügig wählen (deutlich über üblichen Einkaufsbeträgen).

## 8. Bestätigte Scheinprüfer-Einstellung (TB77, Euro)

- DIP 1: SW1–3 = OFF/ON/OFF → **3 Impulse pro 5 €** (5/10/20 € = 3/6/12), SW9 OFF (keine 50 €).
- Mapping: 3 = 5 €, 6 = 10 €, 12 = 20 €. Scheingruppen-Timeout **500 ms**. Getestet 24.12. (700 und 500 ms): alle Scheine korrekt.
- Hinweis: `billValues[17]` → max. 16 Impulse; 50 € nur bei 1 Impuls pro 5 € möglich.
