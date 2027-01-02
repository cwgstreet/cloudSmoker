<table>
  <tr>
    <td valign="middle">

[![GPLv3](https://img.shields.io/badge/Firmware-GPLv3-blue?logo=gnu&style=flat-square)](https://www.gnu.org/licenses/gpl-3.0.html)
[![CC BY-NC-SA 4.0](https://img.shields.io/badge/Hardware-CC_BY--NC--SA_4.0-orange?logo=creativecommons&style=flat-square)](https://creativecommons.org/licenses/by-nc-sa/4.0/)
[![CC BY-NC-SA 4.0](https://img.shields.io/badge/Enclosure-CC_BY--NC--SA_4.0-orange?logo=creativecommons&style=flat-square)](https://creativecommons.org/licenses/by-nc-sa/4.0/)

</td>
    <td align="right" valign="middle">
      <img src="https://raw.githubusercontent.com/cwgstreet/cloudSmoker/main/Images/CloudSmoker2%20graphic%20shadow.png" width="200" alt="cloudSmoker2 logo">
    </td>
  </tr>
</table>

# cloudSmoker2
<img src="https://raw.githubusercontent.com/cwgstreet/cloudSmoker/main/Images/rib_roast_on_webber.jpg" align="right" width="200" alt="cloudSmoker2">

The **cloudSmoker** is a WiFi-enabled barbeque temperature monitor designed to take the guesswork out of low-and-slow cooks.

Building on the reliable foundation of the original cloudSmoker1 2022 release, Version 2 modernises the platform with a focus on precision, expanded capabilities, and a more comprehensive hardware design.

## What's new

* **Four probes.** The pit probe and up to three meat probes. Each meat probe has its own done target and alert.
* **Better measurement.** A 16-bit ADC, bias resistors selected for the probe range, insert detection on every probe, and a guided calibration routine.
* **Power bank monitoring.** The device estimates the charge left in its USB-C power bank, and warns you if the bank looks unlikely to last a 14-hour cook.
* **Compact hardware.** A surface-mount board assembled by JLCPCB, in an enclosure measuring 100 × 100 × 35 mm, smaller than cloudSmoker1's.
* **Alerts to your phone.** Push notifications through ntfy when the pit drifts out of range, a meat probe reaches its target, a cut's cooling reaches food-safety limits, a probe is lost, the power bank is running short, or the device restarts during a cook.
* **Signed updates.** Firmware updates are checked by the device before they're installed, and the device returns to the previous version if a new one fails to start.

## Repository map

| Folder or file | Contents | Licence |
|:--- |:--- |:--- |
| `src/` | Firmware entry point and storage statistics. | GPLv3 |
| `lib/` | Firmware modules, one folder each. These include `pullupdate/` (signed updates and rollback), `calibration/` and `calwizard/` (probe calibration), `cookstore/` (stored cooks), `smokerStates/` (cook state machine), `lcd/` (display), `bleserial/` (Bluetooth serial), `devconfig/` (settings), and drivers for the ADC, power monitor and WiFi. Each module's header names its author and any third-party code it builds on. | GPLv3 |
| `include/`, `test/` | Reserved for shared headers and tests. Each currently holds only a README. | GPLv3 |
| `platformio.ini` | Build environments: `cloudsmoker2` for production, `cloudsmoker2_debug` for bench testing, and `cloudsmoker2_ota` for updating over WiFi. | GPLv3 |
| `docs/` | `calibration-spec.md`, the calibration specification, and `index.html`. | CC BY-NC-SA 4.0 |
| `Hardware/KiCad9/` | KiCad 9 project for the Ver2f board: schematic, PCB, netlist, design rules, the JLCImport part libraries, the STEP model, and SVG and PDF exports. | CC BY-NC-SA 4.0 |
| `Hardware/KiCad9/production/` | JLCPCB order files: the Gerber zip, `bom.csv`, `positions.csv`, `designators.csv` and `netlist.ipc`. The `cloudSmoker_ver2_2f/` folder holds the unzipped Gerbers. `readme.md` explains how to check component positions before ordering. | CC BY-NC-SA 4.0 |
| `Hardware/Thermistor datasheet/` | Datasheets for the Maverick ET-732 and ET-733 probes, which use the Semitec 105GT-2 thermistor. | Third-party. See the documents. |
| `Hardware/` (other) | `cloudSmoker2_Bringup_Procedure_v2-1.pdf` (bring-up procedure), an Adafruit enclosure drawing for the cloudSmoker1 housing, and the `readme.md` and `licence.md` for the folder. | CC BY-NC-SA 4.0. The Adafruit drawing is third-party. |
| `Enclosure/` | FreeCAD enclosure models, with the current design in `cloudSmoker2_enclosure_ver2g.FCStd`. `models/` holds the antenna, encoder, display, jacks, logo and PCB models. `print_files/` holds the 3MF, STEP and sliced G-code for the PETG prints, plus the probe plug stop, probe spool, zip-tie label and snap-fit test files. | CC BY-NC-SA 4.0. The probe spool and plug stop are CC BY 4.0. |
| `Images/` | Photos, diagrams and screenshots used in this README and the wiki. `cloudSmoker2_icon/` holds the logo, and `Construction Images/` and `Cook Images/` hold build and cook photos. | CC BY-NC-SA 4.0 |
| `licence.md` | Full licence texts. | — |

## Documentation

The [wiki](https://github.com/cwgstreet/cloudSmoker/wiki) covers the design, the build and the use of the device. Start here, depending on what you need:

* **Using a cloudSmoker2:** [Quick Start](https://github.com/cwgstreet/cloudSmoker/wiki/Quick-Start), then [Using cloudSmoker2](https://github.com/cwgstreet/cloudSmoker/wiki/Using-cloudSmoker2).
* **Building one:** [Building a cloudSmoker2](https://github.com/cwgstreet/cloudSmoker/wiki/Building-a-cloudSmoker2).
* **Changing the firmware or publishing releases:** [Forking and Modifying](https://github.com/cwgstreet/cloudSmoker/wiki/Forking-and-Modifying).

<p align="center">
  <img width="700" src="https://raw.githubusercontent.com/cwgstreet/cloudSmoker/main/Images/Cook%20Images/Smoked_Brisket_and_CloudSmoker2_Device.png">
  <br>
  <b>cloudSmoker2 in action</b>
</p>
---

## cloudSmoker1 (legacy)

cloudSmoker1 is the first generation, built on an ESP8266 from off-the-shelf modules. It was written up on [Hackaday](https://hackaday.com/2022/08/09/smoking-meat-finds-natural-home-in-the-cloud/) in 2022.

cloudSmoker1 is legacy and is no longer supported. Its code and design are kept on the [`v1-legacy`](https://github.com/cwgstreet/cloudSmoker/tree/v1-legacy) branch for reference only. cloudSmoker2 is a different design on different hardware, so cloudSmoker1 parts and firmware don't work with it.

## Licence

| Part | Licence |
|:--- |:--- |
| Firmware (`src/`, `lib/`, `platformio.ini`) | GNU GPL v3 |
| Hardware (`Hardware/`) | CC BY-NC-SA 4.0 |
| Enclosure (`Enclosure/`) | CC BY-NC-SA 4.0 |
| Images, documentation and `docs/` | CC BY-NC-SA 4.0 |
| cloudSmoker1 (`v1-legacy` branch) | MIT |

The full texts are in [licence.md](licence.md). Third-party libraries and datasheets keep their own licences, and the file headers credit them.
