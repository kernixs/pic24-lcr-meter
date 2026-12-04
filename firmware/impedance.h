#ifndef IMPEDANCE_H
#define IMPEDANCE_H

#include "lcr_types.h"

typedef enum {
    LCR_RESISTOR = 0,
    LCR_INDUCTOR = 1,
    LCR_CAPACITOR = 2,
    LCR_MIXED = 3
} impedance_kind_t;

typedef struct {
    float shunt_ohms;
    float frequency_hz;
    float min_shunt_peak_volts;
    float min_dut_peak_volts;
    float phase_tolerance_degrees;
} impedance_config_t;

typedef struct {
    float resistance_ohms;
    float reactance_ohms;
    float magnitude_ohms;
    float phase_degrees;
    float series_inductance_h;
    float series_capacitance_f;
    impedance_kind_t kind;
} impedance_result_t;

lcr_status_t impedance_measure(const lcr_phasor_t *dut_volts,
                                const lcr_phasor_t *shunt_volts,
                                const impedance_config_t *config,
                                impedance_result_t *result);

#endif
