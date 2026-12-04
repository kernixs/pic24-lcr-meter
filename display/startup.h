#ifndef DISPLAY_STARTUP_H
#define DISPLAY_STARTUP_H

#include "protocol.h"

typedef struct {
    void *context;
    void (*reset)(void *context, bool touch, bool high);
    void (*backlight)(void *context, bool on);
    void (*delay_ms)(void *context, uint16_t milliseconds);
} display_control_t;

typedef struct {
    touch_bus_t input;
    bool (*write)(void *context, uint8_t address, uint8_t reg, uint8_t value);
} touch_startup_bus_t;

bool display_lcd_startup(const lcd_bus_t *bus, const display_control_t *control);
bool display_touch_startup(const touch_startup_bus_t *bus,
                           const display_control_t *control, uint8_t *chip_id);

#endif
