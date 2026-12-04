#ifndef LCR_TYPES_H
#define LCR_TYPES_H

typedef enum {
    LCR_OK = 0,
    LCR_INVALID_ARGUMENT = 1,
    LCR_NONCOHERENT = 2,
    LCR_SATURATED = 3,
    LCR_OPEN = 4,
    LCR_SHORT = 5,
    LCR_NUMERIC_ERROR = 6
} lcr_status_t;

typedef enum {
    LCR_GAIN_1 = 1,
    LCR_GAIN_10 = 10,
    LCR_GAIN_100 = 100
} lcr_gain_t;

typedef struct {
    float real;
    float imag;
} lcr_phasor_t;

#endif
