#include "processor.h"
#include <string.h>
#include <math.h>
#include "range.h"

lcr_status_t measurement_process(const uint16_t *dut, const uint16_t *sense,
                                  size_t count, const measurement_config_t *config,
                                  impedance_result_t *result)
{
    return measurement_process_calibrated(dut, sense, count, config,
        config ? (float)config->dut.gain : 0, config ? (float)config->sense.gain : 0, result);
}

lcr_status_t measurement_process_calibrated(const uint16_t *dut, const uint16_t *sense,
                                            size_t count, const measurement_config_t *config,
                                            float dut_gain, float sense_gain,
                                            impedance_result_t *result)
{
    return measurement_process_compensated(dut, sense, count, config, dut_gain,
                                           sense_gain, NULL, result);
}

lcr_status_t measurement_process_compensated(const uint16_t *dut, const uint16_t *sense,
                                             size_t count, const measurement_config_t *config,
                                             float dut_gain, float sense_gain,
                                             const lcr_phasor_t *open_admittance,
                                             impedance_result_t *result)
{
    if (result == NULL) return LCR_INVALID_ARGUMENT;
    memset(result, 0, sizeof *result);
    if (config == NULL || !isfinite(dut_gain) || dut_gain <= 0
        || (open_admittance && (!isfinite(open_admittance->real)
                               || !isfinite(open_admittance->imag)))
        || !isfinite(sense_gain) || sense_gain <= 0
        || (config->dut_polarity != 1 && config->dut_polarity != -1)
        || (config->sense_polarity != 1 && config->sense_polarity != -1)
        || config->dut.frequency_hz != config->impedance.frequency_hz
        || config->sense.frequency_hz != config->impedance.frequency_hz) {
        return LCR_INVALID_ARGUMENT;
    }
    dft_result_t voltage, shunt;
    lcr_status_t status = dft_measure_codes(dut, count, &config->dut, &voltage);
    if (status != LCR_OK) return status;
    status = dft_measure_codes(sense, count, &config->sense, &shunt);
    if (status != LCR_OK) return status;
    float dut_scale = config->dut_polarity * (float)config->dut.gain / dut_gain;
    float sense_scale = config->sense_polarity * (float)config->sense.gain / sense_gain;
    voltage.peak_volts.real *= dut_scale;
    voltage.peak_volts.imag *= dut_scale;
    shunt.peak_volts.real *= sense_scale;
    shunt.peak_volts.imag *= sense_scale;
    if (open_admittance) {
        float real = voltage.peak_volts.real, imag = voltage.peak_volts.imag;
        shunt.peak_volts.real -= config->impedance.shunt_ohms
            * (open_admittance->real * real - open_admittance->imag * imag);
        shunt.peak_volts.imag -= config->impedance.shunt_ohms
            * (open_admittance->real * imag + open_admittance->imag * real);
    }
    return impedance_measure(&voltage.peak_volts, &shunt.peak_volts,
                             &config->impedance, result);
}

static const unsigned dut_an[] = {0, 10, 9};
static const unsigned sense_an[] = {1, 4, 5};
static const lcr_gain_t nominal_gain[] = {LCR_GAIN_1, LCR_GAIN_10, LCR_GAIN_100};

uint16_t measurement_scan_mask(unsigned dut, unsigned sense)
{
    return dut < 3 && sense < 3 ? (uint16_t)((1U << dut_an[dut]) | (1U << sense_an[sense])) : 0;
}

bool measurement_scan_dut_first(unsigned dut, unsigned sense)
{
    return dut < 3 && sense < 3 && dut_an[dut] < sense_an[sense];
}

bool measurement_range_init(measurement_range_t *range, const float dut[3], const float sense[3])
{
    if (!range || !dut || !sense) return false;
    for (unsigned i = 0; i < 3; ++i) {
        if (!isfinite(dut[i]) || !isfinite(sense[i]) || dut[i] <= 0 || sense[i] <= 0
            || (i && (dut[i] <= dut[i-1] || sense[i] <= sense[i-1]))) return false;
    }
    memset(range, 0, sizeof *range);
    range->limits[0].ceiling = range->limits[1].ceiling = 2;
    memcpy(range->dut_actual, dut, sizeof range->dut_actual);
    memcpy(range->sense_actual, sense, sizeof range->sense_actual);
    return true;
}

static unsigned choose_gain(unsigned current, const float gains[3], const uint16_t *codes,
                             size_t count, measurement_gain_limit_t *limit)
{
    uint16_t low = 1023, high = 0;
    uint32_t sum = 0;
    for (size_t i = 0; i < count; ++i) {
        if (codes[i] < low) low = codes[i];
        if (codes[i] > high) high = codes[i];
        sum += codes[i];
    }
    if (low <= 2 || high >= 1021) {
        if (current) {
            limit->ceiling = current - 1;
            limit->have_reference = false;
        }
        return current ? current - 1 : 0;
    }
    if (!count) return current;
    float mean = (float)sum / count;
    float excursion = high - mean > mean - low ? high - mean : mean - low;
    if (current == limit->ceiling && limit->ceiling < 2) {
        float scale = excursion > limit->excursion ? excursion : limit->excursion;
        if (limit->have_reference && (fabsf(mean - limit->mean) > 16
            || fabsf(excursion - limit->excursion) > .25f * scale)) {
            limit->ceiling = 2;
            limit->have_reference = false;
        } else if (!limit->have_reference) {
            limit->mean = mean;
            limit->excursion = excursion;
            limit->have_reference = true;
        }
    }
    if (current >= limit->ceiling) return current;
    float headroom = 1021 - mean < mean - 2 ? 1021 - mean : mean - 2;
    return excursion * gains[current+1] / gains[current] < .70f * headroom ? current + 1 : current;
}

bool measurement_range_adjust(measurement_range_t *range, const uint16_t *dut,
                               const uint16_t *sense, size_t count)
{
    unsigned v = choose_gain(range->dut, range->dut_actual, dut, count, &range->limits[0]);
    unsigned s = choose_gain(range->sense, range->sense_actual, sense, count, &range->limits[1]);
    bool changed = v != range->dut || s != range->sense;
    range->dut = v;
    range->sense = s;
    return changed;
}

void measurement_range_config(const measurement_range_t *range,
                               const measurement_config_t *base, measurement_config_t *config)
{
    float offset = base->sense.first_sample_seconds - base->dut.first_sample_seconds;
    if (offset < 0) offset = -offset;
    *config = *base;
    bool first = measurement_scan_dut_first(range->dut, range->sense);
    config->dut.first_sample_seconds = first ? 0 : offset;
    config->sense.first_sample_seconds = first ? offset : 0;
    config->dut.gain = nominal_gain[range->dut];
    config->sense.gain = nominal_gain[range->sense];
    config->impedance.min_dut_peak_volts = 4 * base->dut.reference_volts / 1023 / range->dut_actual[range->dut];
    config->impedance.min_shunt_peak_volts = 4 * base->sense.reference_volts / 1023 / range->sense_actual[range->sense];
}
