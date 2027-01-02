#include "crashtrace.h"
#include "log.h"

__NOINIT_ATTR CrashTrace crashTrace;
static constexpr uint32_t TRACE_MAGIC = 0x48545243; // "HTRC"

static const char *const LOOP_NAMES[TL_COUNT] = {
  "-", "Web-Interface", "Display", "Absturzwaechter", "Ton/Relais", "Tastatur",
  "Geld/Ausgabe", "SumUp", "Netz-Pruefung", "Display-Aufbau", "WLAN-Pruefung",
  "Heap/NVS/Guthaben", "Pause" };
static const char *const NET_NAMES[TN_COUNT] = {
  "-", "wartet", "SumUp-Auftrag", "Vorwaermen", "Verbindung schliessen", "Telegram-Versand", "Status-Ping" };

void crashTraceReport(bool crashed) {
  if (crashed && crashTrace.magic == TRACE_MAGIC) {
    uint8_t ls = crashTrace.loopStage < TL_COUNT ? crashTrace.loopStage : 0;
    uint8_t ns = crashTrace.netStage  < TN_COUNT ? crashTrace.netStage  : 0;
    uint32_t last = max(crashTrace.loopMs, crashTrace.netMs);
    logEventf("Absturz-Analyse: Loop \"%s\" vor %lu ms, Netz \"%s\"%s vor %lu ms, Laufzeit %lu s",
              LOOP_NAMES[ls], (unsigned long)(last - crashTrace.loopMs),
              NET_NAMES[ns], ns == TN_SUMUP ? (String(" Op ") + crashTrace.netOp).c_str() : "",
              (unsigned long)(last - crashTrace.netMs), (unsigned long)(last / 1000UL));
  }
  crashTrace = {};
  crashTrace.magic = TRACE_MAGIC;
}
