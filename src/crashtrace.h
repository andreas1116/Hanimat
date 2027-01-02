// =================================================================
//  WEGMARKEN FUER DIE ABSTURZ-ANALYSE (alv)
//  loop() und Netzwerk-Task schreiben laufend, wo sie gerade sind. Der Speicher liegt im
//  .noinit-RAM und uebersteht den Watchdog-Neustart -> beim Start steht im Log, wer wo hing.
// =================================================================
#pragma once
#include <Arduino.h>

enum TraceLoop : uint8_t { TL_NONE, TL_WEB, TL_DISPLAY_TICK, TL_CRASHGUARD, TL_AUDIO_RELAY, TL_KEYPAD,
                           TL_MONEY_DISPENSE, TL_SUMUP, TL_NETCHECK, TL_DISPLAY_UPDATE, TL_WIFI,
                           TL_HOUSEKEEPING, TL_DELAY, TL_COUNT };
enum TraceNet : uint8_t { TN_NONE, TN_WAIT, TN_SUMUP, TN_WARMUP, TN_WARM_CLOSE, TN_TELEGRAM, TN_PING, TN_COUNT };

struct CrashTrace {
  uint32_t magic;
  volatile uint32_t loopMs;
  volatile uint32_t netMs;
  volatile uint8_t  loopStage;
  volatile uint8_t  netStage;
  volatile uint8_t  netOp; // SumUpOp bei TN_SUMUP
};
extern CrashTrace crashTrace;

inline void traceLoop(TraceLoop s) { crashTrace.loopStage = s; crashTrace.loopMs = millis(); }
inline void traceNet(TraceNet s, uint8_t op = 0) { crashTrace.netStage = s; crashTrace.netOp = op; crashTrace.netMs = millis(); }

/** @brief Beim Start: nach einem Absturz die letzten Wegmarken ins Ereignis-Log, dann zuruecksetzen. */
void crashTraceReport(bool crashed);
