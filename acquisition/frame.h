#ifndef LCR_ACQUISITION_FRAME_H
#define LCR_ACQUISITION_FRAME_H

#include <stdint.h>
#include "schedule.h"

extern volatile uint16_t acq_voltage[LCR_ACQ_FRAME_PAIRS];
extern volatile uint16_t acq_sense[LCR_ACQ_FRAME_PAIRS];
extern volatile uint16_t acq_pairs;
extern volatile uint16_t acq_ready;

void acq_store_pair(uint16_t voltage, uint16_t sense);

#endif
