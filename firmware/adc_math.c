#include "adc_math.h"

#include <math.h>
#include <stddef.h>

lcr_status_t lcr_adc_to_volts(uint16_t code, float reference_volts,
                              float *volts)
{
    if (volts == NULL || code > LCR_ADC_MAX_CODE ||
        !isfinite(reference_volts) || reference_volts <= 0.0f) {
        return LCR_INVALID_ARGUMENT;
    }

    *volts = ((float)code / LCR_ADC_MAX_CODE) * reference_volts;
    return LCR_OK;
}
