/* ***************************************************************
 * calwizard.h - batch probe calibration state machine (ice, then boil)
 *
 *   Written with AI assistance (Claude) with review by the author.
 *   Licence (this file): GPLv3
 * ************************************************************* */

#ifndef CALWIZARD_H
#define CALWIZARD_H

#include <Arduino.h>
#include "calibration.h"

enum CalWizStage : uint8_t { CW_OFF, CW_ICE, CW_BOIL_REF, CW_BOIL, CW_DONE, CW_CANCELLED };

// Filled in by the caller once a second, with this tick's button and encoder state.
struct CalWizInput {
  bool plugged[PROBE_COUNT];  // probe inserted
  float measF[PROBE_COUNT];   // degF from the factory curve, NaN if no reading
  float vadc[PROBE_COUNT];    // raw divider voltage
  float railMean;             // rail used for these readings
  bool tap;                   // short press this tick
  bool hold;                  // long press this tick: cancel
  float boilRefEntered;       // degF from the encoder, used on tap in CW_BOIL_REF
};

void calWizStart(int8_t onlyProbe);  // -1 = all probes, else one probe
void calWizTick(const CalWizInput& in);
CalWizStage calWizStage();
bool calWizActive();
bool calWizProbeUsed(uint8_t i);  // selected in this run and plugged in at the last tick
uint8_t calWizLines(char out[][24]);  // one line per selected probe, returns the count (max 4)
const char* calWizHeader();
const char* calWizHint();

#endif  // CALWIZARD_H
