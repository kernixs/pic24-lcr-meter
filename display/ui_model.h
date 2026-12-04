#ifndef UI_MODEL_H
#define UI_MODEL_H

#include <stdbool.h>
#include <stdint.h>
#include "impedance.h"

typedef enum { UI_R = 0, UI_L = 1, UI_C = 2, UI_AUTO = 3 } ui_mode_t;

enum {
    UI_MODE_LEFT = 60,
    UI_MODE_RIGHT = 179,
    UI_MODE_TOP = 174,
    UI_MODE_BOTTOM = 209
};

typedef struct {
    ui_mode_t mode;
    bool contact_latched;
} ui_state_t;

typedef struct {
    char value[16];
    char unit[8];
    char status[20];
    char title[16];
    char details[40];
    bool automatic;
} ui_text_t;

void ui_model_init(ui_state_t *state);
bool ui_model_touch(ui_state_t *state, bool valid, uint8_t fingers,
                    uint16_t x, uint16_t y);
void ui_model_format(ui_mode_t mode, bool have_measurement,
                     lcr_status_t status, const impedance_result_t *result,
                     ui_text_t *text);
void ui_model_format_component(ui_mode_t mode, bool have_measurement,
                               lcr_status_t status, const impedance_result_t *result,
                               ui_text_t *text);

#endif
