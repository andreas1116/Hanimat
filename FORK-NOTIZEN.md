# Notizen – Beobachtungen aus dem Betrieb

Fork-Stand: **V1.6.2-alv** = V1.6.2 von Zenutrix/Hanimat + eigene Erweiterungen + Web-Installer (`installer/`).

## Eigene Erweiterungen (V1.6.2-alv, in Erprobung)

- **Einstellungen sichern/wiederherstellen** (Seite Update): kompletter NVS-Namensraum als JSON-Datei,
  optional mit Zugangsdaten; ohne Guthaben, Kassenstand, Update-Stand, Zähler. `src/backup.cpp`.
- **Anzeigedauer Ausgabe** getrennt von der Relais-Ausgabezeit (Seite Zeiten): Schloss bekommt nur kurz Strom,
  Display zeigt „Fach offen“ länger. Einstellung `disp_show_time`, mind. so lang wie die Relaiszeit.
- Version mit Bindestrich (`-alv`), sonst hält die Update-Prüfung sie für unlesbar und bietet V1.6.2 als „neuer“ an.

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

## Bestätigte Scheinprüfer-Einstellung (TB77, Euro)

- DIP 1: SW1–3 = OFF/ON/OFF → **3 Impulse pro 5 €** (5/10/20 € = 3/6/12), SW9 OFF (keine 50 €).
- Mapping: 3 = 5 €, 6 = 10 €, 12 = 20 €. Scheingruppen-Timeout **500 ms**. Getestet 24.12.: alle Scheine korrekt.
- `billValues[17]` → max. 16 Impulse; 50 € nur bei 1 Impuls pro 5 € möglich.
- Hinweis: Ein zweiter TB77 trägt „10**CN6**102“ statt „10**EU4**003“ – vermutlich China-Währung, nicht für Euro.
