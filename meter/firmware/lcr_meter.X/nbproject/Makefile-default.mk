#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Include project Makefile
ifeq "${IGNORE_LOCAL}" "TRUE"
# do not include local makefile. User is passing all local related variables already
else
include Makefile
# Include makefile containing local settings
ifeq "$(wildcard nbproject/Makefile-local-default.mk)" "nbproject/Makefile-local-default.mk"
include nbproject/Makefile-local-default.mk
endif
endif

# Environment
MKDIR=mkdir -p
RM=rm -f 
MV=mv 
CP=cp 

# Macros
CND_CONF=default
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IMAGE_TYPE=debug
OUTPUT_SUFFIX=elf
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/lcr_meter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/lcr_meter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
endif

ifeq ($(COMPARE_BUILD), true)
COMPARISON_BUILD=-mafrlcsj
else
COMPARISON_BUILD=
endif

# Object Directory
OBJECTDIR=build/${CND_CONF}/${IMAGE_TYPE}

# Distribution Directory
DISTDIR=dist/${CND_CONF}/${IMAGE_TYPE}

# Source Files Quoted if spaced
SOURCEFILES_QUOTED_IF_SPACED=../main.c ../../controller.c ../../pic24_acquisition.c ../../../acquisition/frame.c ../../../measurement/processor.c ../../../firmware/adc_math.c ../../../firmware/gain.c ../../../firmware/dft.c ../../../firmware/impedance.c ../../../display/app.c ../../../display/ui_model.c ../../../display/render.c ../../../display/protocol.c ../../../display/startup.c ../../../display/pic24_bus.c ../../../display/spi_completion.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/_ext/1472/main.o ${OBJECTDIR}/_ext/43898991/controller.o ${OBJECTDIR}/_ext/43898991/pic24_acquisition.o ${OBJECTDIR}/_ext/1465397086/frame.o ${OBJECTDIR}/_ext/1619756147/processor.o ${OBJECTDIR}/_ext/516428682/adc_math.o ${OBJECTDIR}/_ext/516428682/gain.o ${OBJECTDIR}/_ext/516428682/dft.o ${OBJECTDIR}/_ext/516428682/impedance.o ${OBJECTDIR}/_ext/1203156717/app.o ${OBJECTDIR}/_ext/1203156717/ui_model.o ${OBJECTDIR}/_ext/1203156717/render.o ${OBJECTDIR}/_ext/1203156717/protocol.o ${OBJECTDIR}/_ext/1203156717/startup.o ${OBJECTDIR}/_ext/1203156717/pic24_bus.o ${OBJECTDIR}/_ext/1203156717/spi_completion.o
POSSIBLE_DEPFILES=${OBJECTDIR}/_ext/1472/main.o.d ${OBJECTDIR}/_ext/43898991/controller.o.d ${OBJECTDIR}/_ext/43898991/pic24_acquisition.o.d ${OBJECTDIR}/_ext/1465397086/frame.o.d ${OBJECTDIR}/_ext/1619756147/processor.o.d ${OBJECTDIR}/_ext/516428682/adc_math.o.d ${OBJECTDIR}/_ext/516428682/gain.o.d ${OBJECTDIR}/_ext/516428682/dft.o.d ${OBJECTDIR}/_ext/516428682/impedance.o.d ${OBJECTDIR}/_ext/1203156717/app.o.d ${OBJECTDIR}/_ext/1203156717/ui_model.o.d ${OBJECTDIR}/_ext/1203156717/render.o.d ${OBJECTDIR}/_ext/1203156717/protocol.o.d ${OBJECTDIR}/_ext/1203156717/startup.o.d ${OBJECTDIR}/_ext/1203156717/pic24_bus.o.d ${OBJECTDIR}/_ext/1203156717/spi_completion.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/_ext/1472/main.o ${OBJECTDIR}/_ext/43898991/controller.o ${OBJECTDIR}/_ext/43898991/pic24_acquisition.o ${OBJECTDIR}/_ext/1465397086/frame.o ${OBJECTDIR}/_ext/1619756147/processor.o ${OBJECTDIR}/_ext/516428682/adc_math.o ${OBJECTDIR}/_ext/516428682/gain.o ${OBJECTDIR}/_ext/516428682/dft.o ${OBJECTDIR}/_ext/516428682/impedance.o ${OBJECTDIR}/_ext/1203156717/app.o ${OBJECTDIR}/_ext/1203156717/ui_model.o ${OBJECTDIR}/_ext/1203156717/render.o ${OBJECTDIR}/_ext/1203156717/protocol.o ${OBJECTDIR}/_ext/1203156717/startup.o ${OBJECTDIR}/_ext/1203156717/pic24_bus.o ${OBJECTDIR}/_ext/1203156717/spi_completion.o

# Source Files
SOURCEFILES=../main.c ../../controller.c ../../pic24_acquisition.c ../../../acquisition/frame.c ../../../measurement/processor.c ../../../firmware/adc_math.c ../../../firmware/gain.c ../../../firmware/dft.c ../../../firmware/impedance.c ../../../display/app.c ../../../display/ui_model.c ../../../display/render.c ../../../display/protocol.c ../../../display/startup.c ../../../display/pic24_bus.c ../../../display/spi_completion.c



CFLAGS=
ASFLAGS=
LDLIBSOPTIONS=

############# Tool locations ##########################################
# If you copy a project from one host to another, the path where the  #
# compiler is installed may be different.                             #
# If you open this project with MPLAB X in the new host, this         #
# makefile will be regenerated and the paths will be corrected.       #
#######################################################################
# fixDeps replaces a bunch of sed/cat/printf statements that slow down the build
FIXDEPS=fixDeps

.build-conf:  ${BUILD_SUBPROJECTS}
ifneq ($(INFORMATION_MESSAGE), )
	@echo $(INFORMATION_MESSAGE)
endif
	${MAKE}  -f nbproject/Makefile-default.mk ${DISTDIR}/lcr_meter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=24FJ64GA002
MP_LINKER_FILE_OPTION=,--script=p24FJ64GA002.gld
# ------------------------------------------------------------------------------------
# Rules for buildStep: compile
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/_ext/1472/main.o: ../main.c  .generated_files/flags/default/21a2c5b4fa3d0f5468769f32ca2ab355946f48e3 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/main.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/main.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../main.c  -o ${OBJECTDIR}/_ext/1472/main.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1472/main.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/43898991/controller.o: ../../controller.c  .generated_files/flags/default/63c2e29f35e171d271cd271b959c024ea6a73837 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/43898991" 
	@${RM} ${OBJECTDIR}/_ext/43898991/controller.o.d 
	@${RM} ${OBJECTDIR}/_ext/43898991/controller.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../controller.c  -o ${OBJECTDIR}/_ext/43898991/controller.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/43898991/controller.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/43898991/pic24_acquisition.o: ../../pic24_acquisition.c  .generated_files/flags/default/324be7fc5b8e88e10f348f483e9469bbdbddabdd .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/43898991" 
	@${RM} ${OBJECTDIR}/_ext/43898991/pic24_acquisition.o.d 
	@${RM} ${OBJECTDIR}/_ext/43898991/pic24_acquisition.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../pic24_acquisition.c  -o ${OBJECTDIR}/_ext/43898991/pic24_acquisition.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/43898991/pic24_acquisition.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1465397086/frame.o: ../../../acquisition/frame.c  .generated_files/flags/default/62bd79069f0cb57d1306bb385b4fc0eec4a92560 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1465397086" 
	@${RM} ${OBJECTDIR}/_ext/1465397086/frame.o.d 
	@${RM} ${OBJECTDIR}/_ext/1465397086/frame.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../acquisition/frame.c  -o ${OBJECTDIR}/_ext/1465397086/frame.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1465397086/frame.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1619756147/processor.o: ../../../measurement/processor.c  .generated_files/flags/default/e66ff642a81d5beae2937b1cf0c77a7e13659e1c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1619756147" 
	@${RM} ${OBJECTDIR}/_ext/1619756147/processor.o.d 
	@${RM} ${OBJECTDIR}/_ext/1619756147/processor.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../measurement/processor.c  -o ${OBJECTDIR}/_ext/1619756147/processor.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1619756147/processor.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/516428682/adc_math.o: ../../../firmware/adc_math.c  .generated_files/flags/default/745cce1e1c140b209e6d75ff938eb81660d7a04c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/516428682" 
	@${RM} ${OBJECTDIR}/_ext/516428682/adc_math.o.d 
	@${RM} ${OBJECTDIR}/_ext/516428682/adc_math.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../firmware/adc_math.c  -o ${OBJECTDIR}/_ext/516428682/adc_math.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/516428682/adc_math.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/516428682/gain.o: ../../../firmware/gain.c  .generated_files/flags/default/d077483854028c02c0fbe85affe44d15c0bfe920 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/516428682" 
	@${RM} ${OBJECTDIR}/_ext/516428682/gain.o.d 
	@${RM} ${OBJECTDIR}/_ext/516428682/gain.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../firmware/gain.c  -o ${OBJECTDIR}/_ext/516428682/gain.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/516428682/gain.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/516428682/dft.o: ../../../firmware/dft.c  .generated_files/flags/default/9a4a50b57f324d3ce7c9dd0588e79d6ffcf603a7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/516428682" 
	@${RM} ${OBJECTDIR}/_ext/516428682/dft.o.d 
	@${RM} ${OBJECTDIR}/_ext/516428682/dft.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../firmware/dft.c  -o ${OBJECTDIR}/_ext/516428682/dft.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/516428682/dft.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/516428682/impedance.o: ../../../firmware/impedance.c  .generated_files/flags/default/db37fd291ec9fabf95c4a5c7ff3137b4eb4edad4 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/516428682" 
	@${RM} ${OBJECTDIR}/_ext/516428682/impedance.o.d 
	@${RM} ${OBJECTDIR}/_ext/516428682/impedance.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../firmware/impedance.c  -o ${OBJECTDIR}/_ext/516428682/impedance.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/516428682/impedance.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/app.o: ../../../display/app.c  .generated_files/flags/default/659c4be021a8a833f75ef46ea230bf93c2828b1b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/app.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/app.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/app.c  -o ${OBJECTDIR}/_ext/1203156717/app.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/app.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/ui_model.o: ../../../display/ui_model.c  .generated_files/flags/default/473457e563b52a1f17537bdfbf5f885976bb44b3 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/ui_model.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/ui_model.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/ui_model.c  -o ${OBJECTDIR}/_ext/1203156717/ui_model.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/ui_model.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/render.o: ../../../display/render.c  .generated_files/flags/default/b63b8583c2125c357ac80246c04297afa0ab0677 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/render.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/render.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/render.c  -o ${OBJECTDIR}/_ext/1203156717/render.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/render.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/protocol.o: ../../../display/protocol.c  .generated_files/flags/default/ec29129c407ea218ffa7a3d0fb36be9b531b7bae .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/protocol.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/protocol.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/protocol.c  -o ${OBJECTDIR}/_ext/1203156717/protocol.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/protocol.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/startup.o: ../../../display/startup.c  .generated_files/flags/default/585c486af64e5183685e8c58190d4b2cc471d5bc .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/startup.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/startup.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/startup.c  -o ${OBJECTDIR}/_ext/1203156717/startup.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/startup.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/pic24_bus.o: ../../../display/pic24_bus.c  .generated_files/flags/default/fb1a554da1c898676f8146461a5bba7ccab0c534 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/pic24_bus.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/pic24_bus.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/pic24_bus.c  -o ${OBJECTDIR}/_ext/1203156717/pic24_bus.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/pic24_bus.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/spi_completion.o: ../../../display/spi_completion.c  .generated_files/flags/default/361764a00c7a0b5f15d5ef1636ad35e2e96a7355 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/spi_completion.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/spi_completion.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/spi_completion.c  -o ${OBJECTDIR}/_ext/1203156717/spi_completion.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/spi_completion.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
else
${OBJECTDIR}/_ext/1472/main.o: ../main.c  .generated_files/flags/default/a85bdb95db5d99597dc1096e51ef777b9922a848 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/main.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/main.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../main.c  -o ${OBJECTDIR}/_ext/1472/main.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1472/main.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/43898991/controller.o: ../../controller.c  .generated_files/flags/default/684841722b99652864539f778d3cd865ca73ec62 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/43898991" 
	@${RM} ${OBJECTDIR}/_ext/43898991/controller.o.d 
	@${RM} ${OBJECTDIR}/_ext/43898991/controller.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../controller.c  -o ${OBJECTDIR}/_ext/43898991/controller.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/43898991/controller.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/43898991/pic24_acquisition.o: ../../pic24_acquisition.c  .generated_files/flags/default/807b892e96021c0eefe2918d4d3305d9dd9caed5 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/43898991" 
	@${RM} ${OBJECTDIR}/_ext/43898991/pic24_acquisition.o.d 
	@${RM} ${OBJECTDIR}/_ext/43898991/pic24_acquisition.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../pic24_acquisition.c  -o ${OBJECTDIR}/_ext/43898991/pic24_acquisition.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/43898991/pic24_acquisition.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1465397086/frame.o: ../../../acquisition/frame.c  .generated_files/flags/default/419eeee99f603aa617b49f5b0766f018d60fb0e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1465397086" 
	@${RM} ${OBJECTDIR}/_ext/1465397086/frame.o.d 
	@${RM} ${OBJECTDIR}/_ext/1465397086/frame.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../acquisition/frame.c  -o ${OBJECTDIR}/_ext/1465397086/frame.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1465397086/frame.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1619756147/processor.o: ../../../measurement/processor.c  .generated_files/flags/default/30da1a1677610a4ee4bccf6ae9ecdc2eea5052d8 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1619756147" 
	@${RM} ${OBJECTDIR}/_ext/1619756147/processor.o.d 
	@${RM} ${OBJECTDIR}/_ext/1619756147/processor.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../measurement/processor.c  -o ${OBJECTDIR}/_ext/1619756147/processor.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1619756147/processor.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/516428682/adc_math.o: ../../../firmware/adc_math.c  .generated_files/flags/default/5471a7e20c2bf185f1fa74b2b4648fcc64ed74b0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/516428682" 
	@${RM} ${OBJECTDIR}/_ext/516428682/adc_math.o.d 
	@${RM} ${OBJECTDIR}/_ext/516428682/adc_math.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../firmware/adc_math.c  -o ${OBJECTDIR}/_ext/516428682/adc_math.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/516428682/adc_math.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/516428682/gain.o: ../../../firmware/gain.c  .generated_files/flags/default/139692552ddc713daa2d024c2c3223671b17e1ee .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/516428682" 
	@${RM} ${OBJECTDIR}/_ext/516428682/gain.o.d 
	@${RM} ${OBJECTDIR}/_ext/516428682/gain.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../firmware/gain.c  -o ${OBJECTDIR}/_ext/516428682/gain.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/516428682/gain.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/516428682/dft.o: ../../../firmware/dft.c  .generated_files/flags/default/b26b8f3e0e9643ef5934ada984074899b88f3f26 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/516428682" 
	@${RM} ${OBJECTDIR}/_ext/516428682/dft.o.d 
	@${RM} ${OBJECTDIR}/_ext/516428682/dft.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../firmware/dft.c  -o ${OBJECTDIR}/_ext/516428682/dft.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/516428682/dft.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/516428682/impedance.o: ../../../firmware/impedance.c  .generated_files/flags/default/550e1893fdfb31e3c61d91fc007368f554b8123e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/516428682" 
	@${RM} ${OBJECTDIR}/_ext/516428682/impedance.o.d 
	@${RM} ${OBJECTDIR}/_ext/516428682/impedance.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../firmware/impedance.c  -o ${OBJECTDIR}/_ext/516428682/impedance.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/516428682/impedance.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/app.o: ../../../display/app.c  .generated_files/flags/default/ce5541a9565f3082545425d128a07f0ebc85a8d5 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/app.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/app.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/app.c  -o ${OBJECTDIR}/_ext/1203156717/app.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/app.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/ui_model.o: ../../../display/ui_model.c  .generated_files/flags/default/b9548cafd49c2a3a0cb186757e795a5e22ae1065 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/ui_model.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/ui_model.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/ui_model.c  -o ${OBJECTDIR}/_ext/1203156717/ui_model.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/ui_model.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/render.o: ../../../display/render.c  .generated_files/flags/default/9cf56b5ffab0d9488a60f510bdf03be1af986ab7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/render.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/render.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/render.c  -o ${OBJECTDIR}/_ext/1203156717/render.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/render.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/protocol.o: ../../../display/protocol.c  .generated_files/flags/default/b331de6b17f04e788b88e272d79ffe2c3c25e639 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/protocol.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/protocol.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/protocol.c  -o ${OBJECTDIR}/_ext/1203156717/protocol.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/protocol.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/startup.o: ../../../display/startup.c  .generated_files/flags/default/8da4fb90fe2f2a87418cee4ef09a206ac9a57ad6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/startup.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/startup.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/startup.c  -o ${OBJECTDIR}/_ext/1203156717/startup.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/startup.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/pic24_bus.o: ../../../display/pic24_bus.c  .generated_files/flags/default/b4a19d4ef2c3d37c9ca1d119ec79a89acb02e19c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/pic24_bus.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/pic24_bus.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/pic24_bus.c  -o ${OBJECTDIR}/_ext/1203156717/pic24_bus.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/pic24_bus.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1203156717/spi_completion.o: ../../../display/spi_completion.c  .generated_files/flags/default/6192d71bfb211d19d110cf4582b782d538566c7a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1203156717" 
	@${RM} ${OBJECTDIR}/_ext/1203156717/spi_completion.o.d 
	@${RM} ${OBJECTDIR}/_ext/1203156717/spi_completion.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../../display/spi_completion.c  -o ${OBJECTDIR}/_ext/1203156717/spi_completion.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1203156717/spi_completion.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O1 -I"../.." -I"../../../platform" -I"../../../acquisition" -I"../../../measurement" -I"../../../firmware" -I"../../../display" -DLCR_ANALOG_CONFIGURED=1 -DLCR_METER_SHUNT_OHMS=1000.0f -DLCR_BOARD_OPEN_COMPENSATION=1 -msmart-io=1 -Werror -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assemble
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assemblePreproc
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: link
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${DISTDIR}/lcr_meter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk    
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -o ${DISTDIR}/lcr_meter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}  ${OBJECTFILES_QUOTED_IF_SPACED}      -mcpu=$(MP_PROCESSOR_OPTION)        -D__DEBUG=__DEBUG -D__MPLAB_DEBUGGER_SNAP=1  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)   -mreserve=data@0x800:0x81F -mreserve=data@0x820:0x821 -mreserve=data@0x822:0x823 -mreserve=data@0x824:0x825 -mreserve=data@0x826:0x84F   -Wl,,,--defsym=__MPLAB_BUILD=1,--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,-D__DEBUG=__DEBUG,--defsym=__MPLAB_DEBUGGER_SNAP=1,$(MP_LINKER_FILE_OPTION),--stack=256,--check-sections,--data-init,--pack-data,--handles,--isr,--no-gc-sections,--fill-upper=0,--stackguard=16,--no-force-link,--smart-io,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--report-mem,--memorysummary,${DISTDIR}/memoryfile.xml$(MP_EXTRA_LD_POST)  -mdfp="${DFP_DIR}/xc16" 
	
else
${DISTDIR}/lcr_meter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk   
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -o ${DISTDIR}/lcr_meter.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX}  ${OBJECTFILES_QUOTED_IF_SPACED}      -mcpu=$(MP_PROCESSOR_OPTION)        -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -Wl,,,--defsym=__MPLAB_BUILD=1,$(MP_LINKER_FILE_OPTION),--stack=256,--check-sections,--data-init,--pack-data,--handles,--isr,--no-gc-sections,--fill-upper=0,--stackguard=16,--no-force-link,--smart-io,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--report-mem,--memorysummary,${DISTDIR}/memoryfile.xml$(MP_EXTRA_LD_POST)  -mdfp="${DFP_DIR}/xc16" 
	${MP_CC_DIR}/xc16-bin2hex ${DISTDIR}/lcr_meter.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} -a  -omf=elf   -mdfp="${DFP_DIR}/xc16" 
	
endif


# Subprojects
.build-subprojects:


# Subprojects
.clean-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${OBJECTDIR}
	${RM} -r ${DISTDIR}

# Enable dependency checking
.dep.inc: .depcheck-impl

DEPFILES=$(wildcard ${POSSIBLE_DEPFILES})
ifneq (${DEPFILES},)
include ${DEPFILES}
endif
