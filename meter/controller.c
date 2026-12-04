#include "controller.h"
#include <string.h>

static void start_frame(meter_t *meter)
{
    meter->acquiring = meter->source.start(meter->source.context);
    if (!meter->acquiring) {
        meter->source.stop(meter->source.context);
        meter->source_failed = true;
        meter->pending = true;
        meter->status = LCR_NUMERIC_ERROR;
    }
}

bool meter_start(meter_t *meter, display_app_t *display, const meter_source_t *source,
                  const measurement_config_t *config, bool configured)
{
    memset(meter, 0, sizeof *meter);
    meter->display = display;
    meter->source = *source;
    meter->config = *config;
    if (!display_app_update(display, false, LCR_OK, NULL)) return false;
    if (configured) start_frame(meter);
    return true;
}

void meter_enable_smoothing(meter_t *meter)
{
    meter->responsive = true;
    meter_average_reset(&meter->average);
}

void meter_enable_hold(meter_t *meter)
{
    meter_enable_smoothing(meter);
    meter->hold_enabled = true;
    meter_hold_reset(&meter->hold);
}

static bool install_range(meter_t *meter)
{
    if (meter->acquiring) meter->source.stop(meter->source.context);
    meter->acquiring = false;
    meter->pending = false;
    meter_average_reset(&meter->average);
    meter_hold_reset(&meter->hold);
    if (!meter->select_range(meter->source.context, meter->range.dut, meter->range.sense)) {
        meter->source.stop(meter->source.context);
        meter->source_failed = true;
        meter->pending = true;
        meter->status = LCR_NUMERIC_ERROR;
        return false;
    }
    measurement_range_config(&meter->range, &meter->config, &meter->config);
    meter->settling_frames = 1;
    start_frame(meter);
    return !meter->source_failed;
}

bool meter_enable_ranges(meter_t *meter,
                         bool (*select)(void *, unsigned, unsigned),
                         const float dut_gains[3], const float sense_gains[3])
{
    if (!select || !measurement_range_init(&meter->range, dut_gains, sense_gains)) return false;
    meter->ranges_enabled = true;
    meter->select_range = select;
    return install_range(meter);
}

static void complete_frame(meter_t *meter, meter_source_state_t state)
{
    meter->acquiring = false;
    if (state == METER_FRAME_READY && meter->ranges_enabled) {
        if (meter->settling_frames) {
            --meter->settling_frames;
            start_frame(meter);
            return;
        }
        if (measurement_range_adjust(&meter->range, meter->dut, meter->sense,
                                      LCR_ACQ_FRAME_PAIRS)) {
            install_range(meter);
            return;
        }
    }
    meter->pending = true;
    if (state == METER_FRAME_READY) {
        meter->status = meter->ranges_enabled
            ? measurement_process_compensated(meter->dut, meter->sense, LCR_ACQ_FRAME_PAIRS,
                &meter->config, meter->range.dut_actual[meter->range.dut],
                meter->range.sense_actual[meter->range.sense],
                meter->open_compensated && meter->range.dut == 0 && meter->range.sense == 2
                    && meter->config.impedance.frequency_hz == 1000
                    ? &meter->open_admittance : NULL, &meter->result)
            : measurement_process(meter->dut, meter->sense, LCR_ACQ_FRAME_PAIRS,
                                   &meter->config, &meter->result);
    } else {
        meter->source.stop(meter->source.context);
        meter->source_failed = true;
        meter->status = LCR_NUMERIC_ERROR;
    }
    if (meter->responsive) {
        if (meter->status == LCR_OK && meter->hold_enabled) {
            impedance_result_t raw = meter->result;
            meter_hold_push(&meter->hold, &raw, &meter->config.impedance, &meter->result);
        } else if (meter->status == LCR_OK) {
            meter->status = meter_average_push(&meter->average, &meter->result,
                                               &meter->config.impedance, &meter->result);
        }
        if (meter->status != LCR_OK) {
            meter_average_reset(&meter->average);
            meter_hold_reset(&meter->hold);
        }
        if (!meter->source_failed) start_frame(meter);
    }
}

bool meter_step(meter_t *meter)
{
    if (meter->display->failed) {
        if (meter->acquiring) meter->source.stop(meter->source.context);
        meter->acquiring = false;
        return false;
    }
    if (meter->acquiring) {
        meter_source_state_t state = meter->source.poll(meter->source.context,
                                                       meter->dut, meter->sense);
        if (state != METER_WAITING) complete_frame(meter, state);
    }
    if (meter->pending) {
        bool published = meter->responsive && meter->status != LCR_OK
            ? display_app_update_urgent(meter->display, meter->status)
            : display_app_update(meter->display,
                !meter->hold_enabled || meter->hold.locked || meter->status != LCR_OK,
                meter->status, &meter->result);
        if (published) {
            meter->pending = false;
            if (!meter->source_failed && !meter->responsive) start_frame(meter);
        }
    }
    if (display_app_step(meter->display)) return true;
    if (meter->acquiring) meter->source.stop(meter->source.context);
    meter->acquiring = false;
    return false;
}
