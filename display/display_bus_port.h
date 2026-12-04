#ifndef DISPLAY_BUS_PORT_H
#define DISPLAY_BUS_PORT_H

#include <xc.h>

#define BUS_READ(reg) (reg)
#define BUS_WRITE(reg, value) ((reg) = (uint16_t)(value))
#define BUS_POLL() ((void)0)
#define BUS_PPS_UNLOCK() __builtin_write_OSCCONL(OSCCON & (uint16_t)~0x40U)
#define BUS_PPS_LOCK() __builtin_write_OSCCONL(OSCCON | 0x40U)

#endif
