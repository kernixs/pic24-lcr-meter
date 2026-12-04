#include <xc.h>
#include <libpic30.h>
#include "pic24_acquisition.h"
#include "frame.h"
#include "pwm_table.h"

#if PWM_FCY_HZ != LCR_ACQ_FCY_HZ || PWM_PERIOD_COUNTS != LCR_ACQ_PWM_PERIOD_TICKS || PWM_LUT_ENTRIES != LCR_ACQ_LUT_ENTRIES || PWM_EXCITATION_HZ != LCR_ACQ_EXCITATION_HZ
#error PWM and acquisition schedule must agree
#endif

static uint16_t next_sample = 2;
static uint16_t started_at;
static uint16_t selected_mask = 3;
static uint16_t selected_first;
static bool dut_first = true;
enum { FRAME_TIMEOUT_TICKS = 5000 };

void __attribute__((interrupt, no_auto_psv)) _T2Interrupt(void)
{
    OC1RS = pwm_duty[next_sample];
    if (++next_sample == PWM_LUT_ENTRIES) {
        next_sample = 0;
    }
    IFS0bits.T2IF = 0;
}

void __attribute__((interrupt, no_auto_psv)) _ADC1Interrupt(void)
{
    uint16_t voltage = ADC1BUF0;
    uint16_t sense = ADC1BUF1;
    acq_store_pair(voltage, sense);
    if (acq_ready) {
        T3CONbits.TON = 0;
        AD1CON1bits.ASAM = 0;
        AD1CON1bits.SAMP = 0;
        IEC0bits.AD1IE = 0;
    }
    IFS0bits.AD1IF = 0;
}

void pic24_meter_stop(void *context)
{
    (void)context;
    T3CONbits.TON = 0;
    IEC0bits.AD1IE = 0;
    AD1CON1bits.ASAM = 0;
    AD1CON1bits.SAMP = 0;
    AD1CON1bits.ADON = 0;
    IFS0bits.AD1IF = 0;
}

void pic24_meter_acquisition_init(void)
{
    pic24_meter_stop(NULL);
    T2CON = 0;
    TMR2 = 0;
    PR2 = PWM_PERIOD_COUNTS - 1u;
    OC1CON = 0;
    next_sample = 2;
    OC1R = pwm_duty[0];
    OC1RS = pwm_duty[1];
    __builtin_write_OSCCONL(OSCCON & 0xBF);
    RPOR3bits.RP7R = 18;
    __builtin_write_OSCCONL(OSCCON | 0x40);
    TRISBbits.TRISB7 = 0;
    OC1CON = 6;
    IPC1bits.T2IP = 5;
    IFS0bits.T2IF = 0;
    IEC0bits.T2IE = 1;
    T4CON = 0;
    TMR4 = 0;
    PR4 = 0xFFFF;
    IEC1bits.T4IE = 0;
    IFS1bits.T4IF = 0;
    T4CON = 0x8020; /* Fcy/64, nominal four microseconds per tick. */
    T2CONbits.TON = 1;
}

bool pic24_meter_select(void *context, unsigned dut, unsigned sense)
{
    pic24_meter_stop(context);
    uint16_t mask = measurement_scan_mask(dut, sense);
    if (!mask) return false;
    selected_mask = mask;
    selected_first = 0;
    while (!(mask & (1U << selected_first))) ++selected_first;
    dut_first = measurement_scan_dut_first(dut, sense);
    return true;
}

bool pic24_meter_start(void *context)
{
    pic24_meter_stop(context);
    acq_pairs = 0;
    acq_ready = 0;
    T3CON = 0;
    TMR3 = 0;
    PR3 = LCR_ACQ_PR3;
    IEC0bits.T3IE = 0;
    IFS0bits.T3IF = 0;
    TRISA |= 3u;
    PMD1bits.ADC1MD = 0;
    AD1CON1 = 0x0040;
    AD1CON2 = 0x0404;
    AD1CON3 = 0x0101;
    AD1CHS = selected_first;
    AD1CSSL = selected_mask;
    IPC3bits.AD1IP = 4;
    IFS0bits.AD1IF = 0;
    IEC0bits.AD1IE = 1;
    AD1CON1bits.ADON = 1;
    __delay32(LCR_ACQ_FCY_HZ / 100000UL);
    AD1CON1bits.SAMP = 1;
    AD1CON1bits.ASAM = 1;
    started_at = TMR4;
    T3CONbits.TON = 1;
    return true;
}

meter_source_state_t pic24_meter_poll(void *context, uint16_t *dut, uint16_t *sense)
{
    if (acq_ready) {
        pic24_meter_stop(context);
        if (acq_pairs != LCR_ACQ_FRAME_PAIRS) return METER_SOURCE_ERROR;
        for (unsigned i = 0; i < LCR_ACQ_FRAME_PAIRS; ++i) {
            dut[i] = dut_first ? acq_voltage[i] : acq_sense[i];
            sense[i] = dut_first ? acq_sense[i] : acq_voltage[i];
        }
        return METER_FRAME_READY;
    }
    if ((uint16_t)(TMR4 - started_at) >= FRAME_TIMEOUT_TICKS) {
        pic24_meter_stop(context);
        return METER_SOURCE_ERROR;
    }
    return METER_WAITING;
}
