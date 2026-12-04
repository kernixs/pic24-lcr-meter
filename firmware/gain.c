#include "gain.h"

#include <math.h>
#include <stddef.h>

lcr_status_t lcr_restore_gain(float measured_peak_volts, lcr_gain_t gain,
                              float *actual_peak_volts)
{
    if (actual_peak_volts == NULL || !isfinite(measured_peak_volts) ||
        measured_peak_volts < 0.0f ||
        (gain != LCR_GAIN_1 && gain != LCR_GAIN_10 && gain != LCR_GAIN_100)) {
        return LCR_INVALID_ARGUMENT;
    }

    *actual_peak_volts = measured_peak_volts / (float)gain;
    return LCR_OK;
}
