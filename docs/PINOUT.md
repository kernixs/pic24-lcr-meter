# PIC24FJ64GA002 firmware pin assignments

Use physical 28-pin DIP numbers, viewed from above with the notch up. This project pinout follows the pin-assignment table on pages 2-3 of the user's Circuit Design PDF. The original PDF and provisional Downloads/PINOUT.md remain unchanged.

| PIC pin | PIC signal | Assignment |
| --- | --- | --- |
| 1 | MCLR | Reset and ICSP, 10 kohm pull-up to 3.3 V |
| 2 | RA0/AN0 | DUT voltage, gain 1 |
| 3 | RA1/AN1 | Sense-resistor voltage, gain 1 |
| 4 | RB0/PGED1 | ICSP data |
| 5 | RB1/PGEC1 | ICSP clock |
| 6 | RB2/AN4 | Sense-resistor voltage, gain 10 |
| 7 | RB3/AN5 | Sense-resistor voltage, gain 100 |
| 8 | VSS | Ground |
| 9 | RA2/OSCI | Unused with internal oscillator |
| 10 | RA3/OSCO | Unused with internal oscillator |
| 11 | RB4/RP4 | Optional touch interrupt, TP_INT. Reserved input, not display MISO |
| 12 | RA4 | Optional touch reset |
| 13 | VDD | Regulated 3.3 V supply |
| 14 | RB5/RP5 | LCD reset |
| 15 | RB6/RP6 | LCD chip select |
| 16 | RB7/RP7/OC1 | PWM output through added 100 ohm series resistor to excitation/filter input node. Separate heartbeat diagnostic uses this same pin |
| 17 | RB8/SCL1 | Optional touch I2C clock |
| 18 | RB9/SDA1 | Optional touch I2C data |
| 19 | DISVREG | Ground, enabling internal core regulator |
| 20 | VCAP/VDDCORE | Specified 10 uF low-ESR capacitor to ground |
| 21 | RB10/RP10 | SPI1 MOSI, PIC output to display input |
| 22 | RB11/RP11 | SPI1 clock output |
| 23 | RB12/RP12 | LCD backlight control, digital |
| 24 | RB13/RP13 | LCD data/command, digital |
| 25 | RB14/AN10 | DUT voltage, gain 10 |
| 26 | RB15/AN9 | DUT voltage, gain 100 |
| 27 | VSS | Ground |
| 28 | VDD | Regulated 3.3 V supply |

## Display MISO

The circuit report does not assign a PIC input for display MISO. The older provisional breadboard plan repurposed pin 11 for SDI1. The user approved correcting that discrepancy on November 27, 2026. Pin 11 remains TP_INT, including when optional touch support is disabled.

Do not map SDI1 to RP4 or connect display MISO to pin 11 under this plan. Confirm the actual display interface and wiring before implementing SPI reads. Any required additional pin assignment needs explicit resolution against the circuit design. No display SPI driver or MISO PPS mapping has been implemented yet.

Before powering the display, verify its exact connector order, power/ground polarity and signal directions. PIC DIP numbers above are not display connector positions.

## Added PWM series resistor

The user authorized carrying the added 100 ohm resistor into the design. Connection: RB7, physical pin 16 -> 100 ohm series resistor close to the PIC -> separate breadboard node -> reconstruction-filter input when assembled. The purple scope signal wire currently measures that downstream node. Scope ground remains circuit ground. This does not assign another PIC pin.

Include this resistance in the actual filter input-network transfer function, loading, cutoff, gain and phase calculations. It is part of the excitation source path, not the DUT current-sense resistor. Do not add 100 ohms to the impedance calculation or change the PWM duty table solely because this resistor was installed. For a simple first-order RC input only, a series input resistor R would become R + 100 ohms; the complete Butterworth topology must be checked before applying that substitution to a higher-order filter. No numerical filter correction is claimed yet.

The target remains 1.65 + 1.10*sin(2000*pi*t) V, spanning 0.55-2.75 V. Actual filtered amplitude, offset and phase require measurement after assembly. Scope_38 verifies downstream PWM timing and reduced measured edge excursions; direct PIC-side edge voltage remains unresolved.
