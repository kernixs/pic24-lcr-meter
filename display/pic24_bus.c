#include "pic24_bus.h"
#include "spi_completion.h"
#include <display_bus_port.h>
#include <string.h>

enum { I2C_ERRORS = 0x04C0, I2C_ENABLE = 0x8000, SPI_ENABLE = 0x8000 };

void pic24_display_bus_init(void)
{
    BUS_WRITE(SPI1STAT, 0);
    BUS_WRITE(I2C1CON, 0);
    BUS_WRITE(LATB, (BUS_READ(LATB) & (uint16_t)~0x3C60U) | 0x0040);
    BUS_WRITE(LATA, BUS_READ(LATA) & (uint16_t)~0x0010U);
    BUS_WRITE(ODCB, BUS_READ(ODCB) & (uint16_t)~0x3C60U);
    BUS_WRITE(ODCA, BUS_READ(ODCA) & (uint16_t)~0x0010U);
    BUS_WRITE(AD1PCFG, BUS_READ(AD1PCFG) | 0x1800);
    BUS_WRITE(TRISB, (BUS_READ(TRISB) & (uint16_t)~0x3C60U) | 0x0310);
    BUS_WRITE(TRISA, BUS_READ(TRISA) & (uint16_t)~0x0010U);
    BUS_PPS_UNLOCK();
    BUS_WRITE(RPOR5, (BUS_READ(RPOR5) & (uint16_t)~0x1F1FU) | 0x0807);
    BUS_WRITE(RPINR20, (BUS_READ(RPINR20) & (uint16_t)~0x1F1FU) | 0x0B1F);
    BUS_PPS_LOCK();
    BUS_WRITE(IEC0, BUS_READ(IEC0) & (uint16_t)~0x0200U);
    BUS_WRITE(IEC0, BUS_READ(IEC0) & (uint16_t)~0x0400U);
    BUS_WRITE(IEC1, BUS_READ(IEC1) & (uint16_t)~1U);
    BUS_WRITE(IEC1, BUS_READ(IEC1) & (uint16_t)~2U);
    BUS_WRITE(IFS0, BUS_READ(IFS0) & (uint16_t)~0x0200U);
    BUS_WRITE(IFS0, BUS_READ(IFS0) & (uint16_t)~0x0400U);
    BUS_WRITE(IFS1, BUS_READ(IFS1) & (uint16_t)~1U);
    BUS_WRITE(IFS1, BUS_READ(IFS1) & (uint16_t)~2U);
    BUS_WRITE(SPI1CON1, 0x0132);
    BUS_WRITE(SPI1CON2, 0);
    BUS_WRITE(SPI1STAT, SPI_ENABLE);
    BUS_WRITE(I2C1STAT, BUS_READ(I2C1STAT) & (uint16_t)~I2C_ERRORS);
    BUS_WRITE(I2C1BRG, 157);
    BUS_WRITE(I2C1CON, 0x9200);
}

void pic24_lcd_select(void *context, bool active)
{
    (void)context;
    BUS_WRITE(LATB, active ? BUS_READ(LATB) & (uint16_t)~0x0040U
                          : BUS_READ(LATB) | 0x0040);
}

static bool spi_ready(void *context)
{
    (void)context;
    BUS_POLL();
    uint16_t status = BUS_READ(SPI1STAT);
    return (status & 0x8041) == 0x8001;
}

static bool spi_idle(void *context)
{
    (void)context;
    return (BUS_READ(PORTB) & 0x0800) == 0;
}

static void spi_drain(void *context)
{
    (void)context;
    (void)BUS_READ(SPI1BUF);
}

bool pic24_lcd_write(void *context, bool data, uint8_t byte)
{
    const spi_completion_t completion = {NULL, spi_ready, spi_idle, spi_drain};
    (void)context;
    if ((BUS_READ(SPI1STAT) & 0x8040) != SPI_ENABLE) goto abort;
    unsigned remaining = PIC24_DISPLAY_POLL_LIMIT;
    while (BUS_READ(SPI1STAT) & 2) {
        if (remaining-- == 0) goto abort;
        BUS_POLL();
        if (BUS_READ(SPI1STAT) & 0x40) goto abort;
    }
    if ((BUS_READ(SPI1STAT) & 1)
        && !display_spi_finish(&completion, PIC24_DISPLAY_POLL_LIMIT)) goto abort;
    BUS_WRITE(LATB, data ? BUS_READ(LATB) | 0x2000
                        : BUS_READ(LATB) & (uint16_t)~0x2000U);
    BUS_WRITE(SPI1BUF, byte);
    if (display_spi_finish(&completion, PIC24_DISPLAY_POLL_LIMIT)) return true;
abort:
    BUS_WRITE(SPI1STAT, BUS_READ(SPI1STAT) & (uint16_t)~SPI_ENABLE);
    return false;
}

static bool i2c_wait(uint16_t control_clear, uint16_t status_clear, uint16_t status_set)
{
    for (unsigned n = 0; n < PIC24_DISPLAY_POLL_LIMIT; ++n) {
        BUS_POLL();
        uint16_t status = BUS_READ(I2C1STAT);
        if (status & I2C_ERRORS) return false;
        if (!(BUS_READ(I2C1CON) & control_clear) && !(status & status_clear)
            && (status & status_set) == status_set) return true;
    }
    return false;
}

static bool i2c_control(uint16_t command)
{
    BUS_WRITE(I2C1CON, BUS_READ(I2C1CON) | command);
    return i2c_wait(command, 0, 0);
}

static bool i2c_send(uint8_t byte)
{
    BUS_WRITE(I2C1TRN, byte);
    if (!i2c_wait(0, 0x4001, 0)) return false;
    if (BUS_READ(I2C1STAT) & 0x8000) {
        (void)i2c_control(4); /* A NACK still permits a bounded STOP attempt. */
        return false;
    }
    return true;
}

static bool i2c_begin(void)
{
    return (BUS_READ(I2C1CON) & 0x801F) == I2C_ENABLE
        && !(BUS_READ(I2C1STAT) & (I2C_ERRORS | 0x4001))
        && (BUS_READ(PORTB) & 0x0300) == 0x0300;
}

bool pic24_touch_read(void *context, uint8_t address, uint8_t reg,
                      uint8_t *bytes, size_t length)
{
    (void)context;
    if (address != 0x15 || !bytes || length == 0 || length > 5) return false;
    memset(bytes, 0, length);
    if (!i2c_begin() || !i2c_control(1) || !i2c_send(address << 1)
        || !i2c_send(reg) || !i2c_control(2) || !i2c_send((address << 1) | 1)) goto abort;
    for (size_t i = 0; i < length; ++i) {
        BUS_WRITE(I2C1CON, BUS_READ(I2C1CON) | 8);
        if (!i2c_wait(8, 0, 2)) goto abort;
        bytes[i] = (uint8_t)BUS_READ(I2C1RCV);
        BUS_WRITE(I2C1CON, (BUS_READ(I2C1CON) & (uint16_t)~0x20U)
                            | (i + 1 == length ? 0x20 : 0));
        if (!i2c_control(16)) goto abort;
    }
    if (i2c_control(4)) return true;
abort:
    BUS_WRITE(I2C1CON, BUS_READ(I2C1CON) & (uint16_t)~I2C_ENABLE);
    memset(bytes, 0, length);
    return false;
}

bool pic24_touch_write(void *context, uint8_t address, uint8_t reg, uint8_t value)
{
    (void)context;
    if (address != 0x15) return false;
    if (i2c_begin() && i2c_control(1) && i2c_send(address << 1)
        && i2c_send(reg) && i2c_send(value) && i2c_control(4)) return true;
    BUS_WRITE(I2C1CON, BUS_READ(I2C1CON) & (uint16_t)~I2C_ENABLE);
    return false;
}

void pic24_display_reset(void *context, bool touch, bool high)
{
    (void)context;
    if (touch) BUS_WRITE(LATA, high ? BUS_READ(LATA) | 0x10
                                  : BUS_READ(LATA) & (uint16_t)~0x10U);
    else BUS_WRITE(LATB, high ? BUS_READ(LATB) | 0x20
                             : BUS_READ(LATB) & (uint16_t)~0x20U);
}

void pic24_display_backlight(void *context, bool on)
{
    (void)context;
    BUS_WRITE(LATB, on ? BUS_READ(LATB) | 0x1000
                      : BUS_READ(LATB) & (uint16_t)~0x1000U);
}
