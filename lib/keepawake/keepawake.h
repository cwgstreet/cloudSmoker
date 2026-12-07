/* ***************************************************************
 * keepawake.h - periodic CPU load that keeps a power bank from auto-off
 *
 *   Written with AI assistance (Claude) with review by the author.
 *   Licence (this file): GPLv3
 * ************************************************************* */

#ifndef KEEPAWAKE_H
#define KEEPAWAKE_H

#include <Arduino.h>

bool keepAwakeOn();          // current setting
void keepAwakeSet(bool on);  // saves to NVS and applies at once
void keepAwakeTick();        // call once per loop pass

#endif  // KEEPAWAKE_H
