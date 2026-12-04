# Probe calibration: one-page spec

**Purpose.** Let a user calibrate all plugged-in probes in one pass, quickly and safely. Calibration is optional. Accuracy target is 2 to 5 deg F, which is what cooking needs.

**Default.** No calibration. Probes use the factory curve (R25 1 MOhm, B 4608 K). Nothing is flagged.

**Entry point.** Settings > Calibrate probes. Only probes that are plugged in are included.

## Steps

1. **Ice (optional).** Every plugged-in probe sits in the same ice slurry. The screen shows each probe as waiting, settling, or captured. Each probe is captured by its own settle test: std dev under 0.3 deg F over the last 10 readings, with the rail averaged over the same window. The user can skip this step.
2. **Boil.** Same structure in a rolling boil. The user enters one reference temperature for the whole batch, taken from a reference thermometer. Each probe is captured by the same settle test.
3. **Save.** The device computes each probe's correction and saves it. Ice and boil together give gain and offset. Boil only gives an offset, with gain fixed at 1.0.

## Safety rules

These are the only checks.

- The boil reading must be within 5 deg F of the reference. If not, refuse to save and keep the previous values for that probe.
- If an ice point was captured, it must fall between 28 and 36 deg F. Otherwise refuse that point.
- Gain must be 0.9 to 1.1, and offset -9 to +9 deg F. Otherwise refuse.

## Storage

Each probe has one calibration record in NVS, keyed by probe name: PIT, MEAT1, MEAT2, MEAT3. The record holds:

- Ice point: raw voltage (vadc), rail mean, captured deg F, reference deg F, and a timestamp. Empty if skipped.
- Boil point: the same fields.
- Gain and offset, plus a flag showing whether the probe has a saved calibration.

Each point is written to NVS as soon as it is captured, not when the wizard finishes. Gain and offset are derived from the stored points, so they can be recalculated at any time.

## Interruptions

A reset or cancel never loses a point already captured. When the wizard is run again, only the missing points are captured. Cancelling discards only the capture in progress.

## Reset

One action: Settings > Calibrate probes > Reset to factory. It clears all stored points and restores the factory curve for every probe.

## Troubleshooting: calLog

`calLog [PIT|MEAT1|MEAT2|MEAT3]` on the serial terminal, over USB and BLE, prints the selected probes once a second. With no probe name it prints all four. `calLog off` stops it, and `calLog status` shows its state.

- Off at every boot. Not stored in NVS.
- Each line uses the existing CAL format: `CAL <probe> vadc=... rail=... tempF=... t=...`
- Works in any state: home, cook, and calibrate.
- Read-only, so it does not use the yes/no confirmation gate.
- Listed under HELP with the other production commands.
- Compiled into all builds. The DEBUG_CAL_LOG blocks are removed as part of this change.

## Out of scope for the firmware

The meter-based B check and the 150 deg F reference check are documented in the wiki as an optional troubleshooting step for a suspect clone probe. They are not part of the wizard.

## Trade-off to document

Boil-only calibration corrects a simple offset, not a curve difference. Most cooking happens between 150 and 250 deg F, so the boil point is the most useful single point.

## Acceptance test (bench)

- A full batch calibration with all four probes completes in under 5 minutes.
- A reset during the boil stage keeps the ice points captured before it.
- A boil capture 20 deg F below the reference is refused, and the previous values are kept.
- `calLog` prints all four probes over USB and BLE, and is off after a reboot.
