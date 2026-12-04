#include "spi_completion.h"

bool display_spi_finish(const spi_completion_t *io, uint16_t poll_budget)
{
    while (poll_budget != 0) {
        --poll_budget;
        if (io->rx_ready(io->context) && io->clock_idle(io->context)) {
            io->drain(io->context);
            return true;
        }
    }
    return false;
}
