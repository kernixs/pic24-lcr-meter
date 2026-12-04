#include "protocol.h"

static bool write_word(const lcd_bus_t *bus, uint16_t value)
{
    return bus->write(bus->context, true, (uint8_t)(value >> 8))
        && bus->write(bus->context, true, (uint8_t)value);
}

bool gc9a01_write_pixels(const lcd_bus_t *bus, uint16_t x, uint16_t y,
                         uint16_t width, uint16_t height,
                         const uint16_t *pixels, size_t count)
{
    bool ok;
    if (!pixels || !width || !height || x >= LCD_SIZE || y >= LCD_SIZE
        || width > LCD_SIZE - x || height > LCD_SIZE - y
        || count > LCD_SPAN_MAX || count != (uint32_t)width * height) {
        return false;
    }
    bus->select(bus->context, true);
    ok = bus->write(bus->context, false, 0x2A)
        && write_word(bus, x) && write_word(bus, x + width - 1)
        && bus->write(bus->context, false, 0x2B)
        && write_word(bus, y) && write_word(bus, y + height - 1)
        && bus->write(bus->context, false, 0x2C);
    for (size_t i = 0; ok && i < count; ++i) {
        ok = write_word(bus, pixels[i]);
    }
    bus->select(bus->context, false);
    return ok;
}

bool cst816_read(const touch_bus_t *bus, touch_point_t *point)
{
    uint8_t bytes[5];
    uint16_t x, y;
    *point = (touch_point_t){0, 0, 0};
    if (!bus->read(bus->context, 0x15, 0x02, bytes, sizeof bytes)) {
        return false;
    }
    if (bytes[0] == 0) {
        return true;
    }
    x = (uint16_t)((uint16_t)(bytes[1] & 0x0F) << 8) | bytes[2];
    y = (uint16_t)((uint16_t)(bytes[3] & 0x0F) << 8) | bytes[4];
    if (bytes[0] != 1 || x >= LCD_SIZE || y >= LCD_SIZE) {
        return false;
    }
    *point = (touch_point_t){1, x, y};
    return true;
}
