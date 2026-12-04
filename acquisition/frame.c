#include "frame.h"

volatile uint16_t acq_voltage[LCR_ACQ_FRAME_PAIRS];
volatile uint16_t acq_sense[LCR_ACQ_FRAME_PAIRS];
volatile uint16_t acq_pairs;
volatile uint16_t acq_ready;

void acq_store_pair(uint16_t voltage, uint16_t sense)
{
    if (acq_ready) {
        return;
    }
    acq_voltage[acq_pairs] = voltage;
    acq_sense[acq_pairs] = sense;
    if (++acq_pairs == LCR_ACQ_FRAME_PAIRS) {
        acq_ready = 1;
    }
}
