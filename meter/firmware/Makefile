XC16_ROOT := /Applications/microchip/xc16/v2.10
XC16 := $(XC16_ROOT)/bin/xc16-gcc
DEVICE := 24FJ64GA002
LINKER := $(XC16_ROOT)/support/PIC24F/gld/p$(DEVICE).gld
BUILD_DIR ?= build
PROFILE_FLAGS ?=
SOURCES := main.c ../controller.c ../pic24_acquisition.c ../../acquisition/frame.c ../../measurement/processor.c ../../firmware/adc_math.c ../../firmware/gain.c ../../firmware/dft.c ../../firmware/impedance.c ../../display/app.c ../../display/ui_model.c ../../display/render.c ../../display/protocol.c ../../display/startup.c ../../display/pic24_bus.c ../../display/spi_completion.c
HEADERS := $(wildcard ../*.h ../../acquisition/*.h ../../measurement/*.h ../../firmware/*.h ../../display/*.h) ../../platform/pic24_board.h

.PHONY: all clean FORCE
all: $(BUILD_DIR)/lcr_meter.elf $(BUILD_DIR)/lcr_meter.hex

$(BUILD_DIR)/lcr_meter.elf: $(SOURCES) $(HEADERS) Makefile FORCE
	mkdir -p $(BUILD_DIR)
	$(XC16) -mcpu=$(DEVICE) -msmall-data -std=c99 -g -O1 -Wall -Wextra -Werror $(PROFILE_FLAGS) -I.. -I../../platform -I../../acquisition -I../../measurement -I../../firmware -I../../display $(SOURCES) -Wl,--script=$(LINKER),--report-mem,-Map=$(BUILD_DIR)/lcr_meter.map -o $@

$(BUILD_DIR)/lcr_meter.hex: $(BUILD_DIR)/lcr_meter.elf
	$(XC16_ROOT)/bin/xc16-bin2hex $<

clean:
	rm -rf $(BUILD_DIR)
