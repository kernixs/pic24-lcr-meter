#ifndef DFT_H
#define DFT_H

#include <stddef.h>
#include <stdint.h>
#include "lcr_types.h"

#define LCR_DFT_MAX_SAMPLES 128u

typedef struct {
    float sample_rate_hz;
    float frequency_hz;
    float reference_volts;
    float first_sample_seconds;
    lcr_gain_t gain;
} dft_config_t;

typedef struct {
    lcr_phasor_t peak_volts;
    float dc_volts;
} dft_result_t;

lcr_status_t dft_measure_codes(const uint16_t *codes, size_t count,
                                const dft_config_t *config,
                                dft_result_t *result);

#endif
