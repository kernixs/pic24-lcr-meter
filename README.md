# PIC24 LCR meter

Full LCR firmware for the PIC24FJ64GA002 with sinusoidal PWM excitation,
voltage/current ADC sampling, DFT-based impedance calculation, automatic gain
selection and a Waveshare 1.28-inch LCD/touch interface.

## Open the project

1. Install MPLAB X IDE and the XC16 compiler. The verified versions are
   MPLAB X 6.35 and XC16 2.10 with PIC24F-GA-GB_DFP 1.11.479.
2. Clone this repository, keeping its folder structure.
3. In MPLAB X, select **File > Open Project** and open
   **meter/firmware/lcr_meter.X**.
4. Right-click **lcr_meter.X** and select **Set as Main Project**.
5. In Project Properties, select your installed XC16 compiler and connected
   SNAP if prompted. MPLAB regenerates local tool paths for your machine.
6. Select **Clean and Build Main Project**.
7. To program and run on the connected, powered board, use the toolbar's
   **Make and Program Device Main Project** action.

Production output is
`meter/firmware/lcr_meter.X/dist/default/production/lcr_meter.X.production.hex`.
Debug output is
`meter/firmware/lcr_meter.X/dist/default/debug/lcr_meter.X.debug.elf`.
Generated binaries, temporary captures and host-local IDE state are excluded.
The Microchip IDE, compiler and device pack are installed separately.

## Included files

This repository includes only the modular `lcr_meter.X` project, its **16 C
sources and 24 project headers**, build/settings files, pin assignments and
small build-support tools. It does not include the separate consolidated
`lcrmeter2.X`, demonstration projects or hardware diagnostic programs.

| Location | Purpose |
| --- | --- |
| meter/firmware/main.c | Entry point and enabled board profile |
| meter/ | Controller, ADC/PWM driver, averaging and held reading |
| acquisition/ | ADC frame storage, timing constants and PWM lookup table |
| measurement/ | Measurement processing, calibration and gain selection |
| firmware/ | ADC scaling, gain correction, DFT and impedance math |
| display/ | LCD/touch drivers, formatting and rendering |
| platform/ | PIC clock/configuration and board initialization |
| docs/PINOUT.md | Physical PIC/display pin assignments |
| tools/ | Shared excitation settings and table/timing generators |
| meter/project-tests/ | Check that MPLAB source/settings match the firmware |

The project references these folders directly. All source/header files needed
for its build are included; no other local project is required.

## Current board settings

The MPLAB configuration defines `LCR_ANALOG_CONFIGURED=1`,
`LCR_METER_SHUNT_OHMS=1000.0f`, and `LCR_BOARD_OPEN_COMPENSATION=1`.
Header defaults are in `meter/config.h`; compiler-defined values override them.
The configured ADC reference is 3.23 V. DUT high-gain metadata is 99.8x.
Excitation is 1 kHz, PWM carrier 125 kHz and sampling 12.5 ksps per channel.

Open compensation coefficients in main.c are specific to the measured board,
1 kHz and DUT 1x / sense 100x. They must be reviewed for different hardware.
The meter computes readings from measured complex voltage/current, rather than
assuming an expected DUT value. Display hold and component matching are enabled.

The board's DUT 100x voltage stage has been observed saturating near its supply
rail. The firmware rejects clipped stages and falls back to a usable gain;
sufficiently small signals can remain below range and be reported as SHORT.
This is a known hardware/measurement limitation, not a claim that every such DUT
is physically shorted. Accuracy across all R/L/C ranges has not been established.

## Command-line build

After opening the project once to generate your local compiler/tool settings:

```sh
cd meter/firmware/lcr_meter.X
make -f nbproject/Makefile-default.mk .build-conf
make -f nbproject/Makefile-default.mk TYPE_IMAGE=DEBUG_RUN .build-conf
```

On macOS, the installed MPLAB make can be used if the system make is unsuitable.
The parent `meter/firmware/Makefile` also supports direct XC16 builds; its default
compiler location is macOS-specific and may be overridden with `XC16_ROOT`.
Pass the three enabled board defines above through PROFILE_FLAGS for an enabled
analog direct build. A direct build without profile flags disables acquisition.

From the repository root, verify the project source list and configuration with:

```sh
python3 meter/project-tests/check_project.py
```

PINOUT.md includes earlier project-history notes. Its pin table remains the
wiring reference; the current firmware implements the write-only LCD SPI driver
and optional touch. PIC pin 11 stays TP_INT and display MISO is unassigned.
