#ifndef METER_CONTROLLER_H
#define METER_CONTROLLER_H

#include "app.h"
#include "processor.h"
#include "schedule.h"
#include "average.h"
#include "range.h"
#include "hold.h"

typedef enum { METER_WAITING, METER_FRAME_READY, METER_SOURCE_ERROR } meter_source_state_t;
typedef struct {
    void *context;
    bool (*start)(void *context);
    meter_source_state_t (*poll)(void *context, uint16_t *dut, uint16_t *sense);
    void (*stop)(void *context);
} meter_source_t;

typedef struct {
    display_app_t *display;
    meter_source_t source;
    measurement_config_t config;
    uint16_t dut[LCR_ACQ_FRAME_PAIRS];
    uint16_t sense[LCR_ACQ_FRAME_PAIRS];
    impedance_result_t result;
    lcr_status_t status;
    bool acquiring;
    bool pending;
    bool source_failed;
    bool responsive;
    meter_average_t average;
    measurement_range_t range;
    bool ranges_enabled;
    bool hold_enabled;
    meter_hold_t hold;
    bool open_compensated;
    lcr_phasor_t open_admittance;
    unsigned settling_frames;
    bool (*select_range)(void *context, unsigned dut, unsigned sense);
} meter_t;

bool meter_start(meter_t *meter, display_app_t *display, const meter_source_t *source,
                  const measurement_config_t *config, bool configured);
bool meter_step(meter_t *meter);
void meter_enable_smoothing(meter_t *meter);
void meter_enable_hold(meter_t *meter);
bool meter_enable_ranges(meter_t *meter,
                         bool (*select)(void *, unsigned, unsigned),
                         const float dut_gains[3], const float sense_gains[3]);

#endif
