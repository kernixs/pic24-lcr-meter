#ifndef DISPLAY_PIC24_BUS_H
#define DISPLAY_PIC24_BUS_H

#include "protocol.h"

enum { PIC24_DISPLAY_POLL_LIMIT = 2048 };

void pic24_display_bus_init(void);
void pic24_lcd_select(void *context, bool active);
bool pic24_lcd_write(void *context, bool data, uint8_t byte);
bool pic24_touch_read(void *context, uint8_t address, uint8_t reg,
                      uint8_t *bytes, size_t length);
bool pic24_touch_write(void *context, uint8_t address, uint8_t reg, uint8_t value);
void pic24_display_reset(void *context, bool touch, bool high);
void pic24_display_backlight(void *context, bool on);

#endif
