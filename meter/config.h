#ifndef METER_CONFIG_H
#define METER_CONFIG_H

/* Board-specific 1 kHz, DUT 1x/sense 100x open calibration, December 3. */
#ifndef LCR_BOARD_OPEN_COMPENSATION
#define LCR_BOARD_OPEN_COMPENSATION 0
#endif

/* Enable only after confirming the actual analog hardware and shunt. */
#ifndef LCR_ANALOG_CONFIGURED
#define LCR_ANALOG_CONFIGURED 0
#endif
#ifndef LCR_METER_SHUNT_OHMS
#define LCR_METER_SHUNT_OHMS 0.0f
#endif
#ifndef LCR_METER_REFERENCE_VOLTS
#define LCR_METER_REFERENCE_VOLTS 3.23f
#endif
#ifndef LCR_METER_DUT_POLARITY
#define LCR_METER_DUT_POLARITY 1
#endif
#ifndef LCR_METER_SENSE_POLARITY
#define LCR_METER_SENSE_POLARITY 1
#endif
#ifndef LCR_AUTO_GAIN
#define LCR_AUTO_GAIN 1
#endif
#ifndef LCR_METER_DUT_GAIN_100
#define LCR_METER_DUT_GAIN_100 99.8f
#endif

#endif
