#ifndef DISPLAY_RENDER_H
#define DISPLAY_RENDER_H

#include "protocol.h"
#include "ui_model.h"

bool display_render_row(ui_mode_t mode, const ui_text_t *text,
                         uint16_t y, uint16_t row[LCD_SIZE]);

#endif
