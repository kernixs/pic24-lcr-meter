#ifndef DISPLAY_SPI_COMPLETION_H
#define DISPLAY_SPI_COMPLETION_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    void *context;
    bool (*rx_ready)(void *context);
    bool (*clock_idle)(void *context);
    void (*drain)(void *context);
} spi_completion_t;

bool display_spi_finish(const spi_completion_t *io, uint16_t poll_budget);

#endif
