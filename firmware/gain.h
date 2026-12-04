#ifndef GAIN_H
#define GAIN_H

#include "lcr_types.h"

lcr_status_t lcr_restore_gain(float measured_peak_volts, lcr_gain_t gain,
                              float *actual_peak_volts);

#endif
