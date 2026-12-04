#include "dft.h"

#include <math.h>

#include "adc_math.h"
#include "gain.h"

lcr_status_t dft_measure_codes(const uint16_t *codes, size_t count,
                                const dft_config_t *config,
                                dft_result_t *result)
{
    const float two_pi = 6.2831853071795864769f;
    const float coherence_tolerance = 0.00001f;
    float volts_per_code;
    float gain_scale;
    lcr_status_t status;

    if (codes == NULL || config == NULL || result == NULL ||
        count < 4 || count > LCR_DFT_MAX_SAMPLES ||
        !isfinite(config->sample_rate_hz) || config->sample_rate_hz <= 0.0f ||
        !isfinite(config->frequency_hz) || config->frequency_hz <= 0.0f ||
        config->frequency_hz >= config->sample_rate_hz / 2.0f ||
        !isfinite(config->first_sample_seconds)) {
        return LCR_INVALID_ARGUMENT;
    }

    status = lcr_adc_to_volts(1, config->reference_volts, &volts_per_code);
    if (status != LCR_OK) {
        return status;
    }
    status = lcr_restore_gain(1.0f, config->gain, &gain_scale);
    if (status != LCR_OK) {
        return status;
    }

    float cycles = (config->frequency_hz / config->sample_rate_hz) * count;
    float nearest_cycle = floorf(cycles + 0.5f);
    if (nearest_cycle < 1.0f || fabsf(cycles - nearest_cycle) > coherence_tolerance) {
        return LCR_NONCOHERENT;
    }

    uint32_t code_sum = 0;
    int saturated = 0;
    for (size_t i = 0; i < count; ++i) {
        if (codes[i] > LCR_ADC_MAX_CODE) {
            return LCR_INVALID_ARGUMENT;
        }
        if (codes[i] <= LCR_ADC_CLIP_MARGIN ||
            codes[i] >= LCR_ADC_MAX_CODE - LCR_ADC_CLIP_MARGIN) {
            saturated = 1;
        }
        code_sum += codes[i];
    }
    if (saturated) {
        return LCR_SATURATED;
    }

    float phase_cycles = config->frequency_hz * config->first_sample_seconds;
    if (!isfinite(phase_cycles)) {
        return LCR_NUMERIC_ERROR;
    }
    float initial_phase = two_pi * fmodf(phase_cycles, 1.0f);
    float phase_step = two_pi * (config->frequency_hz / config->sample_rate_hz);
    lcr_phasor_t reference = {cosf(initial_phase), -sinf(initial_phase)};
    lcr_phasor_t step = {cosf(phase_step), -sinf(phase_step)};
    lcr_phasor_t sum = {0.0f, 0.0f};
    float mean_code = (float)code_sum / count;

    for (size_t i = 0; i < count; ++i) {
        float centered = codes[i] - mean_code;
        sum.real += centered * reference.real;
        sum.imag += centered * reference.imag;

        float next_real = reference.real * step.real - reference.imag * step.imag;
        reference.imag = reference.real * step.imag + reference.imag * step.real;
        reference.real = next_real;
    }

    float scale = (2.0f / count) * volts_per_code * gain_scale;
    dft_result_t measured;
    measured.peak_volts.real = sum.real * scale;
    measured.peak_volts.imag = sum.imag * scale;
    measured.dc_volts = mean_code * volts_per_code;
    if (!isfinite(measured.peak_volts.real) || !isfinite(measured.peak_volts.imag) ||
        !isfinite(measured.dc_volts)) {
        return LCR_NUMERIC_ERROR;
    }

    *result = measured;
    return LCR_OK;
}
