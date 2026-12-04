#ifndef MEASUREMENT_PROCESSOR_H
#define MEASUREMENT_PROCESSOR_H

#include "dft.h"
#include "impedance.h"

typedef struct {
    dft_config_t dut;
    dft_config_t sense;
    impedance_config_t impedance;
    int dut_polarity;
    int sense_polarity;
} measurement_config_t;

lcr_status_t measurement_process(const uint16_t *dut, const uint16_t *sense,
                                  size_t count, const measurement_config_t *config,
                                  impedance_result_t *result);
lcr_status_t measurement_process_calibrated(const uint16_t *dut, const uint16_t *sense,
                                            size_t count, const measurement_config_t *config,
                                            float dut_gain, float sense_gain,
                                            impedance_result_t *result);
lcr_status_t measurement_process_compensated(const uint16_t *dut, const uint16_t *sense,
                                             size_t count, const measurement_config_t *config,
                                             float dut_gain, float sense_gain,
                                             const lcr_phasor_t *open_admittance,
                                             impedance_result_t *result);

#endif
