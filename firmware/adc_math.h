#ifndef ADC_MATH_H
#define ADC_MATH_H

#include <stdint.h>
#include "lcr_types.h"

#define LCR_ADC_MAX_CODE 1023u
#define LCR_ADC_CLIP_MARGIN 2u

lcr_status_t lcr_adc_to_volts(uint16_t code, float reference_volts,
                              float *volts);

#endif
