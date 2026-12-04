# Full LCR meter project for MPLAB X

Open this folder with **File > Open Project** in MPLAB X:

    meter/firmware/lcr_meter.X

Right-click `lcr_meter.X` in the Projects panel and select **Set as Main Project**.
Use **Clean and Build Main Project** to compile. To load and run on the board,
connect SNAP and target power, select your SNAP if prompted, and use the toolbar
**Make and Program Device Main Project** action. Source entry point is
`../main.c`; all sixteen source files reference the existing project tree.
There are no copied firmware implementations.

The default configuration selects PIC24FJ64GA002, SNAP, XC16 2.10 and O1. It
retains the current enabled board profile: analog acquisition, 1000 ohm shunt,
99.8x DUT gain metadata and the measured board-specific open compensation.
Includes and macros are also visible in Project Properties under XC16.

Production output:

    dist/default/production/lcr_meter.X.production.hex

Debug output:

    dist/default/debug/lcr_meter.X.debug.elf

The original direct-build Makefile remains in the parent folder. To verify that
this MPLAB project still references the same source set and settings, run from
the repository root:

    python3 meter/project-tests/check_project.py

After changes to project properties, MPLAB X regenerates the nbproject
Makefiles. The top-level Makefile retains the C99/small-data compiler flags.
