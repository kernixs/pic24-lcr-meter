#ifndef METER_HOLD_H
#define METER_HOLD_H
#include "impedance.h"
#include <stdbool.h>
#include <string.h>

typedef struct {
    impedance_result_t anchor;
    impedance_result_t held;
    unsigned count;
    unsigned changed;
    bool locked;
} meter_hold_t;

static inline void meter_hold_reset(meter_hold_t *hold)
{
    memset(hold, 0, sizeof *hold);
}

static inline bool meter_hold_differs(const impedance_result_t *a,
                                      const impedance_result_t *b, float limit)
{
    float scale = a->magnitude_ohms > b->magnitude_ohms
        ? a->magnitude_ohms : b->magnitude_ohms;
    if (scale <= 0) return false;
    float r = a->resistance_ohms / scale - b->resistance_ohms / scale;
    float x = a->reactance_ohms / scale - b->reactance_ohms / scale;
    return r * r + x * x > limit * limit;
}

static inline bool meter_hold_push(meter_hold_t *hold,
                                   const impedance_result_t *raw,
                                   const impedance_config_t *config,
                                   impedance_result_t *result)
{
    if (hold->locked) {
        hold->changed = meter_hold_differs(raw, &hold->held, .05f)
            ? hold->changed + 1 : 0;
        if (hold->changed < 3) {
            *result = hold->held;
            return true;
        }
        meter_hold_reset(hold);
    }
    if (hold->count && meter_hold_differs(raw, &hold->anchor, .02f)) {
        meter_hold_reset(hold);
    }
    if (!hold->count) hold->anchor = *raw;
    /* Accumulate all eight consistent readings, rather than a rolling window. */
    float weight = 1.0f / (hold->count + 1);
    hold->held.resistance_ohms += (raw->resistance_ohms - hold->held.resistance_ohms) * weight;
    hold->held.reactance_ohms += (raw->reactance_ohms - hold->held.reactance_ohms) * weight;
    if (++hold->count < 8) return false;
    lcr_phasor_t mean = {hold->held.resistance_ohms, hold->held.reactance_ohms};
    const lcr_phasor_t unit = {1, 0};
    impedance_config_t derived = *config;
    derived.shunt_ohms = 1;
    derived.min_dut_peak_volts = 0;
    derived.min_shunt_peak_volts = 0;
    hold->locked = impedance_measure(&mean, &unit, &derived, &hold->held) == LCR_OK;
    if (hold->locked) *result = hold->held;
    else meter_hold_reset(hold);
    return hold->locked;
}
#endif
