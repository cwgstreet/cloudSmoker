/* ***************************************************************
 * calibration.h - library to manage calibration coefficients of thermistor probes
 *
 *   Ref: https://github.com/cwgstreet/cloudSmoker/wiki/Calibration
 *
 *   C W Greenstreet, cloudSmoker2, 31Oct2026
 *   Licence (this file): GPLv3
 *
 *   Written with AI assistance (Claude) with review by the author.
 * ************************************************************* */

#ifndef CALIBRATION_H
#define CALIBRATION_H

#include <Arduino.h>

// Probe identities follow the labels: jack 1 = PIT, 2 = MEAT1, 3 = MEAT2, 4 = MEAT3
enum ProbeId : uint8_t { PROBE_PIT = 0, PROBE_MEAT1, PROBE_MEAT2, PROBE_MEAT3, PROBE_COUNT };

struct ProbeCal {
  float gain;    // a
  float offset;  // b, degrees F
};

void calInit();                                     // load from NVS, defaults if absent
bool calSet(ProbeId id, float gain, float offset);  // validate, save to NVS, update RAM
void calReset(ProbeId id);                          // back to identity (a = 1, b = 0)

// Applies the correction to a temperature in degF.
// NaN (no probe) passes through unchanged, so the done logic still sees "no data".
float calApplyF(ProbeId id, float tempF);
void calPollSerial();  // calShow / calReset / cal / railV commands

// formatted serial terminal command summary, printed on first encoder move and by "help"
void calPrintHelp();

// Measured bias supply: the +5 V rail feeding the thermistor dividers, in volts.
// Defaults to 5.00 V until set. Stored in NVS.
float calRailV();
bool calSetRailV(float volts);

// calLog: per-probe readings on the serial terminal, off at boot
bool calLogWanted(ProbeId id);  // true if calLog is on for this probe
bool calLogAnyOn();             // true if calLog is on for any probe
void calLogTick();              // prints the selected probes once a second

// Stored calibration points (one ice and one boil per probe). measF is the reading from the
// factory curve when captured; refF is the reference the fit uses (32.0 for ice).
struct CalPoint {
  float vadc;   // raw divider voltage, for diagnostics
  float rail;   // rail voltage used for the capture
  float measF;  // measured degF from the factory curve
  float refF;   // reference degF
};
bool calPointSave(ProbeId id, bool boil, const CalPoint& p);  // false if NVS write failed
bool calPointLoad(ProbeId id, bool boil, CalPoint& out);      // false if no point stored
bool calPointPresent(ProbeId id, bool boil);
void calPointClear(ProbeId id);                               // removes both points for one probe

// Gain and offset from the stored points. Returns 0 no points, 1 ice only, 2 boil only,
// 3 both, or -1 if the two points are too close together to fit a gain.
int calSolveFromPoints(ProbeId id, float& gain, float& offset);
bool calLimitsOk(float gain, float offset);  // same limits calSet enforces

#endif  // CALIBRATION_H