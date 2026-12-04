#include "pic24_board.h"
#include <libpic30.h>
#include <math.h>
#include "controller.h"
#include "pic24_acquisition.h"
#include "pic24_bus.h"
#include "config.h"

#pragma config I2C1SEL = PRI
#if LCR_FCY_HZ != LCR_ACQ_FCY_HZ
#error Board and acquisition clocks must agree
#endif

static display_app_t display;
static meter_t meter;
volatile uint16_t meter_firmware_status;

static void delay_ms(void *context, uint16_t milliseconds)
{
    (void)context;
    while (milliseconds--) __delay32(LCR_FCY_HZ / 1000UL);
}

int main(void)
{
    const lcd_bus_t lcd = {NULL, pic24_lcd_select, pic24_lcd_write};
    const touch_startup_bus_t touch = {{NULL, pic24_touch_read}, pic24_touch_write};
    const display_control_t control = {
        NULL, pic24_display_reset, pic24_display_backlight, delay_ms
    };
    const meter_source_t source = {NULL, pic24_meter_start, pic24_meter_poll, pic24_meter_stop};
    const measurement_config_t config = {
        .dut = {LCR_ACQ_CHANNEL_RATE_HZ, LCR_ACQ_EXCITATION_HZ,
                LCR_METER_REFERENCE_VOLTS, 0, LCR_GAIN_1},
        .sense = {LCR_ACQ_CHANNEL_RATE_HZ, LCR_ACQ_EXCITATION_HZ,
                  LCR_METER_REFERENCE_VOLTS,
                  (float)LCR_ACQ_CHANNEL_OFFSET_TICKS / LCR_ACQ_FCY_HZ, LCR_GAIN_1},
        .impedance = {LCR_METER_SHUNT_OHMS, LCR_ACQ_EXCITATION_HZ, .001f, .001f, 1},
        .dut_polarity = LCR_METER_DUT_POLARITY,
        .sense_polarity = LCR_METER_SENSE_POLARITY
    };
    static const impedance_result_t initial = {
        .resistance_ohms = 0, .reactance_ohms = 0, .magnitude_ohms = 0,
        .phase_degrees = 0, .series_inductance_h = 0, .series_capacitance_f = 0,
        .kind = LCR_MIXED
    };
    bool configured = LCR_ANALOG_CONFIGURED
        && isfinite(config.impedance.shunt_ohms) && config.impedance.shunt_ohms > 0
        && isfinite(config.dut.reference_volts) && config.dut.reference_volts > 0
        && (config.dut_polarity == 1 || config.dut_polarity == -1)
        && (config.sense_polarity == 1 || config.sense_polarity == -1);
    lcr_board_init();
    pic24_display_bus_init();
    pic24_meter_acquisition_init();
    bool healthy = display_app_start(&display, &lcd, &touch, &control, &initial);
    if (healthy) {
        display_app_enable_partial_updates(&display);
        display_app_enable_top_to_bottom(&display);
        display.component_modes = true;
        delay_ms(NULL, 100);
        healthy = meter_start(&meter, &display, &source, &config, configured);
        meter_enable_hold(&meter);
#if LCR_BOARD_OPEN_COMPENSATION
        meter.open_compensated = true;
        meter.open_admittance = (lcr_phasor_t){1.000289047e-6f, 1.415779020e-7f};
#endif
        if (healthy && configured && LCR_AUTO_GAIN) {
            const float dut_gains[] = {1, 10, LCR_METER_DUT_GAIN_100};
            const float sense_gains[] = {1, 10, 100};
            healthy = meter_enable_ranges(&meter, pic24_meter_select, dut_gains, sense_gains);
        }
    }
    meter_firmware_status = healthy ? (configured ? 2 : 1) : 3;
    for (;;) {
        if (healthy && !meter_step(&meter)) {
            healthy = false;
            meter_firmware_status = 3;
        }
        if (!healthy || display.next_row == LCD_SIZE) delay_ms(NULL, 1);
    }
}
