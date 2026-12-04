#ifndef METER_AVERAGE_H
#define METER_AVERAGE_H
#include "impedance.h"
#include <string.h>

enum { METER_AVERAGE_READINGS = 4 };
typedef struct {
    float real[METER_AVERAGE_READINGS];
    float imag[METER_AVERAGE_READINGS];
    impedance_result_t last;
    unsigned count;
    unsigned next;
} meter_average_t;

static inline void meter_average_reset(meter_average_t *average)
{
    memset(average, 0, sizeof *average);
}

static inline lcr_status_t meter_average_push(meter_average_t *average,
                                const impedance_result_t *raw,
                                const impedance_config_t *config,
                                impedance_result_t *result)
{
    if (average->count) {
        float scale = raw->magnitude_ohms > average->last.magnitude_ohms
            ? raw->magnitude_ohms : average->last.magnitude_ohms;
        if (scale > 0) {
            float dr = raw->resistance_ohms / scale - average->last.resistance_ohms / scale;
            float dx = raw->reactance_ohms / scale - average->last.reactance_ohms / scale;
            if (dr * dr + dx * dx > .0625f) meter_average_reset(average);
        }
    }
    average->last = *raw;
    average->real[average->next] = raw->resistance_ohms;
    average->imag[average->next] = raw->reactance_ohms;
    average->next = (average->next + 1) % METER_AVERAGE_READINGS;
    if (average->count < METER_AVERAGE_READINGS) ++average->count;
    lcr_phasor_t mean = {0, 0};
    const lcr_phasor_t unit = {1, 0};
    for (unsigned i = 0; i < average->count; ++i) {
        mean.real += average->real[i] / average->count;
        mean.imag += average->imag[i] / average->count;
    }
    impedance_config_t derived = *config;
    derived.shunt_ohms = 1;
    derived.min_dut_peak_volts = 0;
    derived.min_shunt_peak_volts = 0;
    return impedance_measure(&mean, &unit, &derived, result);
}

#endif
