/* ***************************************************************
 * calwizard.cpp - batch probe calibration state machine (ice, then boil)
 *
 *   Written with AI assistance (Claude) with review by the author.
 *   Licence (this file): GPLv3
 * ************************************************************* */

#include "calwizard.h"

#include <math.h>
#include <stdio.h>

namespace {

const float ICE_REF_F = 32.0f;   // ice bath reference, degF
const float ICE_MIN_F = 28.0f;   // ice points outside 28 to 36 degF are refused
const float ICE_MAX_F = 36.0f;
const float BOIL_TOL_F = 5.0f;   // boil points more than this from the reference are refused
const float SETTLE_SD_F = 0.3f;  // std dev of the last 10 readings that counts as settled
const char* const NAMES[PROBE_COUNT] = {"PIT", "MEAT1", "MEAT2", "MEAT3"};

enum RunState : uint8_t { RS_WAIT, RS_SETTLING, RS_CAPTURED, RS_REFUSED, RS_SKIPPED };

struct Run {
  RunState st;
  bool plugged;
  float win[10];
  uint8_t n;
  float last;  // latest measured degF
  float mean;  // settled degF, once captured
};

CalWizStage stage = CW_OFF;
bool selected[PROBE_COUNT];
Run runs[PROBE_COUNT];
float boilRef = NAN;

void resetRuns() {
  for (uint8_t i = 0; i < PROBE_COUNT; i++) {
    runs[i].st = RS_WAIT;
    runs[i].plugged = false;
    runs[i].n = 0;
    runs[i].last = NAN;
    runs[i].mean = NAN;
  }
}

// Clears the settle state of the selected probes for a new stage, keeping the plugged flags.
void resetWindows() {
  for (uint8_t i = 0; i < PROBE_COUNT; i++) {
    if (!selected[i]) continue;
    runs[i].st = RS_WAIT;
    runs[i].n = 0;
    runs[i].mean = NAN;
  }
}

// Adds one reading to the window. Returns true when the last 10 readings have settled, and sets
// mean. A NaN reading clears the window.
bool windowAdd(Run& r, float x, float& mean) {
  if (isnan(x)) {
    r.n = 0;
    return false;
  }
  if (r.n < 10) {
    r.win[r.n++] = x;
  } else {
    for (uint8_t i = 1; i < 10; i++) {
      r.win[i - 1] = r.win[i];
    }
    r.win[9] = x;
  }
  if (r.n < 10) {
    return false;
  }
  float sum = 0.0f;
  for (uint8_t i = 0; i < 10; i++) {
    sum += r.win[i];
  }
  mean = sum / 10.0f;
  float var = 0.0f;
  for (uint8_t i = 0; i < 10; i++) {
    float d = r.win[i] - mean;
    var += d * d;
  }
  return sqrtf(var / 10.0f) < SETTLE_SD_F;
}

// Still needs a capture: plugged in, and waiting or settling.
bool pending(const Run& r) {
  return r.plugged && (r.st == RS_WAIT || r.st == RS_SETTLING);
}

bool anyPending() {
  for (uint8_t i = 0; i < PROBE_COUNT; i++) {
    if (selected[i] && pending(runs[i])) {
      return true;
    }
  }
  return false;
}

// Updates the plugged flag and latest reading of each selected probe. Returns true if any
// selected probe is plugged in.
bool refresh(const CalWizInput& in) {
  bool anyPlugged = false;
  for (uint8_t i = 0; i < PROBE_COUNT; i++) {
    if (!selected[i]) continue;
    runs[i].plugged = in.plugged[i];
    runs[i].last = in.measF[i];
    if (in.plugged[i]) {
      anyPlugged = true;
    }
  }
  return anyPlugged;
}

void skipPending() {
  for (uint8_t i = 0; i < PROBE_COUNT; i++) {
    if (selected[i] && pending(runs[i])) {
      runs[i].st = RS_SKIPPED;
    }
  }
}

void tickIce(const CalWizInput& in) {
  if (in.hold) {
    stage = CW_CANCELLED;
    return;
  }
  if (!refresh(in)) {
    stage = CW_DONE;
    return;
  }
  if (in.tap) {
    skipPending();
    stage = CW_BOIL_REF;
    return;
  }
  for (uint8_t i = 0; i < PROBE_COUNT; i++) {
    if (!selected[i] || !pending(runs[i])) continue;
    Run& r = runs[i];
    r.st = RS_SETTLING;
    float m = NAN;
    if (!windowAdd(r, in.measF[i], m)) continue;
    r.mean = m;
    if (m < ICE_MIN_F || m > ICE_MAX_F) {
      r.st = RS_REFUSED;
      continue;
    }
    CalPoint p = {in.vadc[i], in.railMean, m, ICE_REF_F};
    r.st = calPointSave((ProbeId)i, false, p) ? RS_CAPTURED : RS_REFUSED;
  }
  if (!anyPending()) {
    stage = CW_BOIL_REF;
  }
}

void tickBoilRef(const CalWizInput& in) {
  if (in.hold) {
    stage = CW_CANCELLED;
    return;
  }
  refresh(in);
  if (in.tap) {
    boilRef = in.boilRefEntered;
    resetWindows();
    stage = CW_BOIL;
  }
}

void tickBoil(const CalWizInput& in) {
  if (in.hold) {
    stage = CW_CANCELLED;
    return;
  }
  if (!refresh(in)) {
    stage = CW_DONE;
    return;
  }
  if (in.tap) {
    skipPending();
    stage = CW_DONE;
    return;
  }
  for (uint8_t i = 0; i < PROBE_COUNT; i++) {
    if (!selected[i] || !pending(runs[i])) continue;
    Run& r = runs[i];
    r.st = RS_SETTLING;
    float m = NAN;
    if (!windowAdd(r, in.measF[i], m)) continue;
    r.mean = m;
    if (fabsf(m - boilRef) > BOIL_TOL_F) {
      r.st = RS_REFUSED;
      continue;
    }
    CalPoint p = {in.vadc[i], in.railMean, m, boilRef};
    r.st = calPointSave((ProbeId)i, true, p) ? RS_CAPTURED : RS_REFUSED;
  }
  if (!anyPending()) {
    stage = CW_DONE;
  }
}

}  // namespace

void calWizStart(int8_t onlyProbe) {
  for (uint8_t i = 0; i < PROBE_COUNT; i++) {
    selected[i] = (onlyProbe < 0) || (i == onlyProbe);
  }
  resetRuns();
  boilRef = NAN;
  stage = CW_ICE;
}

void calWizTick(const CalWizInput& in) {
  switch (stage) {
    case CW_ICE:
      tickIce(in);
      break;
    case CW_BOIL_REF:
      tickBoilRef(in);
      break;
    case CW_BOIL:
      tickBoil(in);
      break;
    default:
      break;  // off, done or cancelled: nothing to do
  }
}

CalWizStage calWizStage() { return stage; }

bool calWizProbeUsed(uint8_t i) { return i < PROBE_COUNT && selected[i] && runs[i].plugged; }

bool calWizActive() { return stage == CW_ICE || stage == CW_BOIL_REF || stage == CW_BOIL; }

// Line format: "PIT   settling   38.1F". Unplugged probes show "unplugged" and no reading.
uint8_t calWizLines(char out[][24]) {
  uint8_t k = 0;
  for (uint8_t i = 0; i < PROBE_COUNT && k < 4; i++) {
    if (!selected[i]) continue;
    const Run& r = runs[i];
    const char* state = "waiting";
    if (!r.plugged && (r.st == RS_WAIT || r.st == RS_SETTLING)) {
      state = "unplugged";
    } else if (r.st == RS_SETTLING) {
      state = "settling";
    } else if (r.st == RS_CAPTURED) {
      state = "stored";
    } else if (r.st == RS_REFUSED) {
      state = "refused";
    } else if (r.st == RS_SKIPPED) {
      state = "skipped";
    }
    float v = (r.st == RS_CAPTURED) ? r.mean : r.last;
    if (isnan(v)) {
      snprintf(out[k], 24, "%-5s %-9s    --", NAMES[i], state);
    } else {
      snprintf(out[k], 24, "%-5s %-9s %5.1fF", NAMES[i], state, v);
    }
    k++;
  }
  return k;
}

const char* calWizHeader() {
  switch (stage) {
    case CW_ICE:       return "ICE (recommended)";
    case CW_BOIL_REF:  return "BOIL REFERENCE";
    case CW_BOIL:      return "BOIL POINT";
    case CW_DONE:      return "CALIBRATION";
    case CW_CANCELLED: return "CANCELLED";
    default:           return "";
  }
}

const char* calWizHint() {
  switch (stage) {
    case CW_ICE:       return "Press to skip";
    case CW_BOIL_REF:  return "Press when in boil";
    case CW_BOIL:      return "Press: skip unfinished";
    case CW_DONE:
    case CW_CANCELLED: return "Press to finish";
    default:           return "";
  }
}
