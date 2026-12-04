#ifndef MEASUREMENT_RANGE_H
#define MEASUREMENT_RANGE_H
#include <stdbool.h>
#include "processor.h"

typedef struct {
    unsigned ceiling;
    bool have_reference;
    float mean, excursion;
} measurement_gain_limit_t;

typedef struct {
    unsigned dut, sense;
    float dut_actual[3], sense_actual[3];
    measurement_gain_limit_t limits[2];
} measurement_range_t;
bool measurement_range_init(measurement_range_t *range, const float dut[3], const float sense[3]);
bool measurement_range_adjust(measurement_range_t *range, const uint16_t *dut,
                               const uint16_t *sense, size_t count);
uint16_t measurement_scan_mask(unsigned dut, unsigned sense);
bool measurement_scan_dut_first(unsigned dut, unsigned sense);
void measurement_range_config(const measurement_range_t *range,
                               const measurement_config_t *base, measurement_config_t *config);
#endif
