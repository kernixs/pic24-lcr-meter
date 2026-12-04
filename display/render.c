#include "render.h"
#include <string.h>

static const char font_characters[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ.-kmnu+";
static const uint8_t font[][7] = {
    {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14},
    {14,17,1,2,4,8,31}, {30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2}, {31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14}, {31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14}, {14,17,17,15,1,1,14},
    {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30},
    {14,17,16,16,16,17,14}, {30,17,17,17,17,17,30},
    {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15}, {17,17,17,31,17,17,17},
    {14,4,4,4,4,4,14}, {7,2,2,2,2,18,12},
    {17,18,20,24,20,18,17}, {16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17}, {17,25,21,19,17,17,17},
    {14,17,17,17,17,17,14}, {30,17,17,30,16,16,16},
    {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30}, {31,4,4,4,4,4,4},
    {17,17,17,17,17,17,14}, {17,17,17,17,17,10,4},
    {17,17,17,21,21,21,10}, {17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4}, {31,1,2,4,8,16,31},
    {0,0,0,0,0,6,6}, {0,0,0,31,0,0,0},
    {16,16,18,20,24,20,18}, {0,0,26,21,21,21,21},
    {0,0,30,17,17,17,17}, {0,0,17,17,17,19,13}, {0,4,4,31,4,4,0}
};

static uint8_t glyph_row(unsigned char character, unsigned y)
{
    static const uint8_t omega[] = {14,17,17,17,10,10,27};
    static const uint8_t micro[] = {0,0,17,17,19,29,16};
    static const uint8_t degree[] = {6,9,9,6,0,0,0};
    if (character == 0x7F) return omega[y];
    if (character == 0x80) return micro[y];
    if (character == 0x81) return degree[y];
    const char *found = strchr(font_characters, character);
    return found ? font[found - font_characters][y] : 0;
}

static void text_row(uint16_t *row, uint16_t y, const char *text,
                      unsigned top, unsigned scale, uint16_t color)
{
    size_t length = strlen(text);
    if (!length || y < top || y >= top + 7 * scale) return;
    int left = (LCD_SIZE - ((int)length * 6 - 1) * (int)scale) / 2;
    for (size_t i = 0; i < length; ++i) {
        uint8_t bits = glyph_row((unsigned char)text[i], (y - top) / scale);
        for (unsigned column = 0; column < 5; ++column) {
            if (!(bits & (1U << (4 - column)))) continue;
            for (unsigned pixel = 0; pixel < scale; ++pixel) {
                int x = left + ((int)i * 6 + (int)column) * (int)scale + (int)pixel;
                if (x >= 0 && x < LCD_SIZE) row[x] = color;
            }
        }
    }
}

bool display_render_row(ui_mode_t mode, const ui_text_t *text,
                         uint16_t y, uint16_t row[LCD_SIZE])
{
    if ((unsigned)mode > UI_AUTO || y >= LCD_SIZE) return false;
    for (unsigned x = 0; x < LCD_SIZE; ++x) row[x] = 0;
    if (y >= UI_MODE_TOP && y <= UI_MODE_BOTTOM) {
        for (unsigned x = UI_MODE_LEFT; x <= UI_MODE_RIGHT; ++x) {
            bool edge = x < UI_MODE_LEFT + 2 || x > UI_MODE_RIGHT - 2
                || y < UI_MODE_TOP + 2 || y > UI_MODE_BOTTOM - 2;
            row[x] = edge ? 0x07FF : 0x0841;
        }
    }
    text_row(row, y, text->title, 42, 2, 0x07FF);
    if (text->automatic && strcmp(text->title, "AUTO") != 0) {
        text_row(row, y, "AUTO", 68, 1, 0x07FF);
    }
    text_row(row, y, text->value, 92, 4, 0xFFFF);
    char unit[sizeof text->unit];
    memcpy(unit, text->unit, sizeof unit);
    size_t length = strlen(unit);
    if (length >= 3 && strcmp(unit + length - 3, "Ohm") == 0) {
        unit[length - 3] = 0x7F;
        unit[length - 2] = '\0';
    } else if (unit[0] == 'u') {
        unit[0] = (char)0x80;
    }
    text_row(row, y, unit, 132, 2, 0xFFFF);
    if (text->details[0]) {
        char details[sizeof text->details + 1];
        size_t length = strlen(text->details);
        memcpy(details, text->details, length);
        details[length] = (char)0x81;
        details[length + 1] = '\0';
        text_row(row, y, details, 146, 1, 0x8410);
    }
    text_row(row, y, text->status, 154, 1, 0x8410);
    text_row(row, y, "MODE", 185, 2, 0xFFFF);
    int32_t dy = (int32_t)y * 2 - 239;
    for (unsigned x = 0; x < LCD_SIZE; ++x) {
        int32_t dx = (int32_t)x * 2 - 239;
        if (dx * dx + dy * dy > 57600L) row[x] = 0;
    }
    return true;
}
