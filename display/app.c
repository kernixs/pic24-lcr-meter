#include "app.h"
#include "render.h"

#include <stdio.h>
#include <string.h>

static const struct { uint16_t x, y, width, height; } regions[] = {
    {24, 92, 192, 28}, {52, 154, 136, 7}, {56, 42, 128, 14},
    {100, 68, 40, 7}, {80, 132, 80, 14}, {0, 146, 240, 7}
};

static unsigned region_index(const display_app_t *app)
{
    static const uint8_t top_down[] = {2, 3, 0, 4, 5, 1};
    return app->top_to_bottom ? top_down[app->region] : app->region;
}

static void prepare_frame(display_app_t *app)
{
    if (app->component_modes) {
        ui_model_format_component(app->ui.mode, app->have_measurement, app->status,
                                  &app->measurement, &app->text);
    } else {
        ui_model_format(app->ui.mode, app->have_measurement, app->status,
                        &app->measurement, &app->text);
    }
    if (!app->live && strcmp(app->text.status, "OK") == 0) {
        strcpy(app->text.status, "DEMO");
    } else if (!app->live) {
        char status[sizeof app->text.status];
        strcpy(status, app->text.status);
        snprintf(app->text.status, sizeof app->text.status, "DEMO: %.13s", status);
    }
    app->partial_frame = app->partial_updates && app->backlight_on;
    app->region = 0;
    app->next_row = app->partial_frame ? regions[region_index(app)].y : 0;
}

void display_app_enable_partial_updates(display_app_t *app)
{
    app->partial_updates = true;
}

void display_app_enable_top_to_bottom(display_app_t *app)
{
    app->top_to_bottom = true;
}

bool display_app_update_urgent(display_app_t *app, lcr_status_t status)
{
    if (app->failed || status == LCR_OK) return false;
    if (app->live && app->have_measurement && app->status == status) return true;
    app->live = true;
    app->have_measurement = true;
    app->status = status;
    memset(&app->measurement, 0, sizeof app->measurement);
    prepare_frame(app);
    return true;
}

bool display_app_start(display_app_t *app, const lcd_bus_t *lcd,
                       const touch_startup_bus_t *touch,
                       const display_control_t *control,
                       const impedance_result_t *demo)
{
    uint8_t identity;
    memset(app, 0, sizeof *app);
    app->lcd = *lcd;
    app->touch = *touch;
    app->control = *control;
    app->measurement = *demo;
    app->have_measurement = true;
    app->status = LCR_OK;
    ui_model_init(&app->ui);
    prepare_frame(app);
    if (!display_lcd_startup(&app->lcd, &app->control)) {
        app->failed = true;
        return false;
    }
    app->touch_available = display_touch_startup(&app->touch, &app->control, &identity);
    return true;
}

bool display_app_update(display_app_t *app, bool have_measurement,
                        lcr_status_t status, const impedance_result_t *result)
{
    if (app->failed || (app->next_row != 0 && app->next_row != LCD_SIZE)
        || (have_measurement && status == LCR_OK && result == NULL)) return false;
    app->live = true;
    app->have_measurement = have_measurement;
    app->status = status;
    if (have_measurement && status == LCR_OK) app->measurement = *result;
    else memset(&app->measurement, 0, sizeof app->measurement);
    prepare_frame(app);
    return true;
}

bool display_app_step(display_app_t *app)
{
    if (app->failed) return false;
    if (app->touch_available) {
        touch_point_t point;
        bool valid = cst816_read(&app->touch.input, &point);
        if (ui_model_touch(&app->ui, valid, point.fingers, point.x, point.y)) {
            prepare_frame(app);
        }
    }
    if (app->next_row == LCD_SIZE) return true;
    unsigned index = app->partial_frame ? region_index(app) : 0;
    uint16_t x = app->partial_frame ? regions[index].x : 0;
    uint16_t width = app->partial_frame ? regions[index].width : LCD_SIZE;
    if (!display_render_row(app->ui.mode, &app->text, app->next_row, app->row)
        || !gc9a01_write_pixels(&app->lcd, x, app->next_row,
                                width, 1, app->row + x, width)) {
        app->failed = true;
        app->backlight_on = false;
        app->control.backlight(app->control.context, false);
        return false;
    }
    ++app->next_row;
    if (app->partial_frame && app->next_row == regions[index].y + regions[index].height) {
        ++app->region;
        app->next_row = app->region < sizeof regions / sizeof regions[0]
            ? regions[region_index(app)].y : LCD_SIZE;
    }
    if (app->next_row == LCD_SIZE && !app->backlight_on) {
        app->control.backlight(app->control.context, true);
        app->backlight_on = true;
    }
    return true;
}
