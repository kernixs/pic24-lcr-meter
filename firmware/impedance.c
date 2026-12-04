#include "impedance.h"

#include <math.h>
#include <stddef.h>

static float magnitude(float real, float imag)
{
    float larger = real < 0 ? -real : real;
    float smaller = imag < 0 ? -imag : imag;
    if (smaller > larger) {
        float swap = larger;
        larger = smaller;
        smaller = swap;
    }
    if (larger == 0) return 0;
    float ratio = smaller / larger;
    return larger * sqrtf(1.0f + ratio * ratio);
}

lcr_status_t impedance_measure(const lcr_phasor_t *dut_volts,
                                const lcr_phasor_t *shunt_volts,
                                const impedance_config_t *config,
                                impedance_result_t *result)
{
    const float two_pi = 6.2831853071795864769f;

    if (dut_volts == NULL || shunt_volts == NULL || config == NULL || result == NULL ||
        !isfinite(dut_volts->real) || !isfinite(dut_volts->imag) ||
        !isfinite(shunt_volts->real) || !isfinite(shunt_volts->imag) ||
        !isfinite(config->shunt_ohms) || config->shunt_ohms <= 0.0f ||
        !isfinite(config->frequency_hz) || config->frequency_hz <= 0.0f ||
        !isfinite(config->min_shunt_peak_volts) || config->min_shunt_peak_volts < 0.0f ||
        !isfinite(config->min_dut_peak_volts) || config->min_dut_peak_volts < 0.0f ||
        !isfinite(config->phase_tolerance_degrees) ||
        config->phase_tolerance_degrees < 0.0f || config->phase_tolerance_degrees >= 45.0f) {
        return LCR_INVALID_ARGUMENT;
    }

    float shunt_magnitude = magnitude(shunt_volts->real, shunt_volts->imag);
    float dut_magnitude = magnitude(dut_volts->real, dut_volts->imag);
    if (!isfinite(shunt_magnitude) || !isfinite(dut_magnitude)) {
        return LCR_NUMERIC_ERROR;
    }
    if (shunt_magnitude <= config->min_shunt_peak_volts) {
        return LCR_OPEN;
    }
    if (dut_magnitude <= config->min_dut_peak_volts) {
        return LCR_SHORT;
    }

    lcr_phasor_t reference = {
        shunt_volts->real / shunt_magnitude,
        shunt_volts->imag / shunt_magnitude
    };
    lcr_phasor_t ratio = {
        dut_volts->real / shunt_magnitude,
        dut_volts->imag / shunt_magnitude
    };
    impedance_result_t measured;
    measured.resistance_ohms =
        (ratio.real * reference.real + ratio.imag * reference.imag) * config->shunt_ohms;
    measured.reactance_ohms =
        (ratio.imag * reference.real - ratio.real * reference.imag) * config->shunt_ohms;
    measured.magnitude_ohms = magnitude(measured.resistance_ohms, measured.reactance_ohms);
    measured.phase_degrees = atan2f(measured.reactance_ohms, measured.resistance_ohms)
                             * (360.0f / two_pi);
    if (measured.phase_degrees >= 180.0f) {
        measured.phase_degrees -= 360.0f;
    }

    measured.series_inductance_h = 0.0f;
    measured.series_capacitance_f = 0.0f;
    if (measured.reactance_ohms > 0.0f) {
        measured.series_inductance_h = (measured.reactance_ohms / config->frequency_hz) / two_pi;
    } else if (measured.reactance_ohms < 0.0f) {
        measured.series_capacitance_f = (-1.0f / measured.reactance_ohms / config->frequency_hz) / two_pi;
    }

    if (!isfinite(measured.resistance_ohms) || !isfinite(measured.reactance_ohms) ||
        !isfinite(measured.magnitude_ohms) || !isfinite(measured.phase_degrees) ||
        !isfinite(measured.series_inductance_h) || !isfinite(measured.series_capacitance_f)) {
        return LCR_NUMERIC_ERROR;
    }

    float tolerance = config->phase_tolerance_degrees;
    if (fabsf(measured.phase_degrees) <= tolerance) {
        measured.kind = LCR_RESISTOR;
    } else if (fabsf(measured.phase_degrees - 90.0f) <= tolerance) {
        measured.kind = LCR_INDUCTOR;
    } else if (fabsf(measured.phase_degrees + 90.0f) <= tolerance) {
        measured.kind = LCR_CAPACITOR;
    } else {
        measured.kind = LCR_MIXED;
    }

    *result = measured;
    return LCR_OK;
}
