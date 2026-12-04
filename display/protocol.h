#ifndef DISPLAY_PROTOCOL_H
#define DISPLAY_PROTOCOL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { LCD_SIZE = 240, LCD_SPAN_MAX = LCD_SIZE };

typedef struct {
    void *context;
    void (*select)(void *context, bool active);
    bool (*write)(void *context, bool data, uint8_t byte);
} lcd_bus_t;

typedef struct {
    void *context;
    bool (*read)(void *context, uint8_t address, uint8_t reg,
                 uint8_t *bytes, size_t length);
} touch_bus_t;

typedef struct { uint8_t fingers; uint16_t x, y; } touch_point_t;

bool gc9a01_write_pixels(const lcd_bus_t *bus, uint16_t x, uint16_t y,
                         uint16_t width, uint16_t height,
                         const uint16_t *pixels, size_t count);
bool cst816_read(const touch_bus_t *bus, touch_point_t *point);

#endif
