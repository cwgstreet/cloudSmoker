/* ***************************************************************
 * keepawake.cpp - periodic CPU load that keeps a power bank from auto-off
 *
 *   The load is CPU-only. It does not touch WiFi or BLE, so it cannot
 *   trigger the WiFi/BLE coexistence assert. Work is done in short
 *   slices, one per loop pass, so the encoder and probe reads stay live.
 *
 *   Written with AI assistance (Claude) with review by the author.
 *   Licence (this file): GPLv3
 * ************************************************************* */

#include "keepawake.h"

#include "devconfig.h"

namespace {

const uint32_t PERIOD_MS = 8000;       // start a pulse this often
const uint32_t PULSE_US = 500000;      // each pulse is 500 ms of work
const uint32_t SLICE_US = 4000;        // work done per loop pass

bool loaded = false;        // setting read from NVS yet?
bool enabled = false;
bool active = false;        // a pulse is in progress
uint32_t lastPulseMs = 0;   // when the last pulse finished
uint32_t workedUs = 0;      // work done in the current pulse
volatile uint32_t sink = 1; // stops the compiler removing the work

// Busy work for about budgetUs microseconds.
void burn(uint32_t budgetUs) {
  uint32_t start = micros();
  while ((uint32_t)(micros() - start) < budgetUs) {
    for (uint16_t i = 0; i < 200; i++) {
      sink = sink * 1664525UL + 1013904223UL;
    }
  }
}

}  // namespace

bool keepAwakeOn() {
  if (!loaded) {
    enabled = devKeepAwake();  // devConfigBegin has run by the time loop() starts
    loaded = true;
    lastPulseMs = millis();
  }
  return enabled;
}

void keepAwakeSet(bool on) {
  devSetKeepAwake(on);
  enabled = on;
  loaded = true;
  active = false;
  workedUs = 0;
  lastPulseMs = millis();
}

void keepAwakeTick() {
  if (!keepAwakeOn()) {
    return;
  }

  if (!active) {
    if ((uint32_t)(millis() - lastPulseMs) < PERIOD_MS) {
      return;  // not time for a pulse yet
    }
    active = true;
    workedUs = 0;
  }

  uint32_t slice = PULSE_US - workedUs;
  if (slice > SLICE_US) {
    slice = SLICE_US;
  }
  burn(slice);
  workedUs += slice;

  if (workedUs >= PULSE_US) {
    active = false;
    lastPulseMs = millis();
  }
}

