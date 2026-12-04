#ifndef METER_PIC24_ACQUISITION_H
#define METER_PIC24_ACQUISITION_H
#include "controller.h"
void pic24_meter_acquisition_init(void);
bool pic24_meter_start(void *context);
meter_source_state_t pic24_meter_poll(void *context, uint16_t *dut, uint16_t *sense);
void pic24_meter_stop(void *context);
bool pic24_meter_select(void *context, unsigned dut, unsigned sense);
#endif
