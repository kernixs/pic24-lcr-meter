#ifndef DISPLAY_APP_H
#define DISPLAY_APP_H

#include "startup.h"
#include "ui_model.h"

typedef struct {
    ui_state_t ui;
    ui_text_t text;
    uint16_t next_row;
    bool touch_available;
    bool failed;
    bool backlight_on;
    bool live;
    bool have_measurement;
    lcr_status_t status;
    bool partial_updates;
    bool partial_frame;
    unsigned region;
    bool top_to_bottom;
    bool component_modes;
    uint16_t row[LCD_SIZE];
    lcd_bus_t lcd;
    touch_startup_bus_t touch;
    display_control_t control;
    impedance_result_t measurement;
} display_app_t;

bool display_app_start(display_app_t *app, const lcd_bus_t *lcd,
                       const touch_startup_bus_t *touch,
                       const display_control_t *control,
                       const impedance_result_t *demo);
bool display_app_step(display_app_t *app);
bool display_app_update(display_app_t *app, bool have_measurement,
                        lcr_status_t status, const impedance_result_t *result);
void display_app_enable_partial_updates(display_app_t *app);
void display_app_enable_top_to_bottom(display_app_t *app);
bool display_app_update_urgent(display_app_t *app, lcr_status_t status);

#endif
