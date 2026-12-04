#include "ui_model.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

void ui_model_format_component(ui_mode_t mode, bool have_measurement,
                               lcr_status_t status, const impedance_result_t *result,
                               ui_text_t *text)
{
    impedance_result_t component;
    if (have_measurement && status == LCR_OK && result->kind == LCR_MIXED
        && isfinite(result->resistance_ohms) && result->resistance_ohms >= 0) {
        component = *result;
        /* Recognize reactive behavior with series loss, beyond the phase guard. */
        if (result->phase_degrees > 5 && result->phase_degrees <= 90
            && result->reactance_ohms > 0) component.kind = LCR_INDUCTOR;
        else if (result->phase_degrees < -5 && result->phase_degrees >= -90
                 && result->reactance_ohms < 0) component.kind = LCR_CAPACITOR;
        result = &component;
    }
    ui_model_format(mode, have_measurement, status, result, text);
    if (have_measurement && status == LCR_OK && (unsigned)mode < UI_AUTO
        && (unsigned)result->kind != (unsigned)mode) {
        strcpy(text->value, "---");
        text->unit[0] = '\0';
        strcpy(text->status, "UNMATCHED");
    }
}

void ui_model_init(ui_state_t *state)
{
    state->mode = UI_AUTO;
    state->contact_latched = false;
}

bool ui_model_touch(ui_state_t *state, bool valid, uint8_t fingers,
                    uint16_t x, uint16_t y)
{
    if (!valid || fingers > 1) {
        state->contact_latched = true;
        return false;
    }
    if (fingers == 0) {
        state->contact_latched = false;
        return false;
    }
    if (state->contact_latched) {
        return false;
    }
    state->contact_latched = true;
    if (x < UI_MODE_LEFT || x > UI_MODE_RIGHT
        || y < UI_MODE_TOP || y > UI_MODE_BOTTOM) {
        return false;
    }
    state->mode = state->mode == UI_AUTO ? UI_R : (ui_mode_t)(state->mode + 1);
    return true;
}

static void unavailable(ui_text_t *text, const char *status)
{
    strcpy(text->value, "---");
    text->unit[0] = '\0';
    strcpy(text->status, status);
}

static void format_value(ui_mode_t mode, float value, ui_text_t *text)
{
    static const char *const units[][4] = {
        {"Ohm", "kOhm", "MOhm", NULL},
        {"uH", "mH", "H", NULL},
        {"nF", "uF", "mF", "F"}
    };
    unsigned unit = 0;
    unsigned unit_count;
    uint32_t milli;

    if (!isfinite(value)) {
        unavailable(text, "ERROR");
        return;
    }
    if (mode != UI_R && value <= 0) {
        unavailable(text, mode == UI_L ? "NOT L" : "NOT C");
        return;
    }
    if (value < 0) {
        unavailable(text, "ERROR");
        return;
    }

    if (mode == UI_L) value *= 1e6f;
    if (mode == UI_C) value *= 1e9f;
    unit_count = mode == UI_C ? 4 : 3;
    while (value >= 1000 && unit + 1 < unit_count) {
        value /= 1000;
        ++unit;
    }
    if (value >= 1000) {
        unavailable(text, "OVER RANGE");
        return;
    }
    milli = (uint32_t)(value * 1000 + 0.5f);
    if (milli >= 1000000UL) {
        if (unit + 1 == unit_count) {
            unavailable(text, "OVER RANGE");
            return;
        }
        ++unit;
        milli = 1000;
    }
    if (milli == 0 && value > 0) {
        unavailable(text, "UNDER RANGE");
        return;
    }
    snprintf(text->value, sizeof text->value, "%lu.%03lu",
             (unsigned long)(milli / 1000), (unsigned long)(milli % 1000));
    strcpy(text->unit, units[mode][unit]);
    strcpy(text->status, "OK");
}

void ui_model_format(ui_mode_t mode, bool have_measurement,
                     lcr_status_t status, const impedance_result_t *result,
                     ui_text_t *text)
{
    static const char *const titles[] = {"RESISTOR", "INDUCTOR", "CAPACITOR", "AUTO"};
    memset(text, 0, sizeof *text);
    if ((unsigned)mode > UI_AUTO) {
        unavailable(text, "ERROR");
        return;
    }
    text->automatic = mode == UI_AUTO;
    strcpy(text->title, titles[mode]);
    if (!have_measurement) {
        unavailable(text, "NO MEASUREMENT");
        return;
    }
    if (status != LCR_OK) {
        switch (status) {
        case LCR_SATURATED: unavailable(text, "CLIPPING"); break;
        case LCR_OPEN: unavailable(text, "OPEN"); break;
        case LCR_SHORT: unavailable(text, "SHORT"); break;
        default: unavailable(text, "ERROR"); break;
        }
        return;
    }
    ui_mode_t value_mode = mode;
    ui_text_t magnitude;
    if (text->automatic) {
        if (!isfinite(result->magnitude_ohms) || result->magnitude_ohms < 0
            || !isfinite(result->phase_degrees) || result->phase_degrees < -180
            || result->phase_degrees >= 180) {
            unavailable(text, "ERROR");
            return;
        }
        format_value(UI_R, result->magnitude_ohms, &magnitude);
        if (strcmp(magnitude.status, "OK") != 0) {
            unavailable(text, magnitude.status);
            return;
        }
        switch (result->kind) {
        case LCR_RESISTOR: value_mode = UI_R; break;
        case LCR_INDUCTOR: value_mode = UI_L; break;
        case LCR_CAPACITOR: value_mode = UI_C; break;
        case LCR_MIXED: value_mode = UI_AUTO; break;
        default: unavailable(text, "ERROR"); return;
        }
    }
    float value;
    switch (value_mode) {
    case UI_R: value = result->resistance_ohms; break;
    case UI_L: value = result->series_inductance_h; break;
    case UI_C: value = result->series_capacitance_f; break;
    default: value = result->magnitude_ohms; break;
    }
    format_value(value_mode == UI_AUTO ? UI_R : value_mode, value, text);
    if (text->automatic && strcmp(text->status, "OK") == 0) {
        strcpy(text->title, titles[value_mode]);
        unsigned tenths = (unsigned)(fabsf(result->phase_degrees) * 10 + .5f);
        char sign = result->phase_degrees < 0 && tenths != 0 ? '-' : '+';
        snprintf(text->details, sizeof text->details, "Z %s %s P %c%u.%u",
                 magnitude.value, magnitude.unit, sign, tenths / 10, tenths % 10);
    }
}
