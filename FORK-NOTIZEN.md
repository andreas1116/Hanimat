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
