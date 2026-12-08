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
MKDIR=gnumkdir -p
RM=rm -f 
MV=mv 
CP=cp 

# Macros
CND_CONF=default
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IMAGE_TYPE=debug
OUTPUT_SUFFIX=elf
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/NeuroPlayV2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/NeuroPlayV2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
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
SOURCEFILES_QUOTED_IF_SPACED=drivers/oled.c drivers/joystick.c drivers/i2c.c games/stop_the_watch.c games/snake.c games/snake_app.c system/menu.c system/timer.c system/graphics.c system/neuroplay.c main.c drivers/buttons.c drivers/leds.c system/hardware_test.c drivers/neopixel.c drivers/buzzer.c games/Memorygame.c games/reaction.c games/quickdraw.c games/directional.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/drivers/oled.o ${OBJECTDIR}/drivers/joystick.o ${OBJECTDIR}/drivers/i2c.o ${OBJECTDIR}/games/stop_the_watch.o ${OBJECTDIR}/games/snake.o ${OBJECTDIR}/games/snake_app.o ${OBJECTDIR}/system/menu.o ${OBJECTDIR}/system/timer.o ${OBJECTDIR}/system/graphics.o ${OBJECTDIR}/system/neuroplay.o ${OBJECTDIR}/main.o ${OBJECTDIR}/drivers/buttons.o ${OBJECTDIR}/drivers/leds.o ${OBJECTDIR}/system/hardware_test.o ${OBJECTDIR}/drivers/neopixel.o ${OBJECTDIR}/drivers/buzzer.o ${OBJECTDIR}/games/Memorygame.o ${OBJECTDIR}/games/reaction.o ${OBJECTDIR}/games/quickdraw.o ${OBJECTDIR}/games/directional.o
POSSIBLE_DEPFILES=${OBJECTDIR}/drivers/oled.o.d ${OBJECTDIR}/drivers/joystick.o.d ${OBJECTDIR}/drivers/i2c.o.d ${OBJECTDIR}/games/stop_the_watch.o.d ${OBJECTDIR}/games/snake.o.d ${OBJECTDIR}/games/snake_app.o.d ${OBJECTDIR}/system/menu.o.d ${OBJECTDIR}/system/timer.o.d ${OBJECTDIR}/system/graphics.o.d ${OBJECTDIR}/system/neuroplay.o.d ${OBJECTDIR}/main.o.d ${OBJECTDIR}/drivers/buttons.o.d ${OBJECTDIR}/drivers/leds.o.d ${OBJECTDIR}/system/hardware_test.o.d ${OBJECTDIR}/drivers/neopixel.o.d ${OBJECTDIR}/drivers/buzzer.o.d ${OBJECTDIR}/games/Memorygame.o.d ${OBJECTDIR}/games/reaction.o.d ${OBJECTDIR}/games/quickdraw.o.d ${OBJECTDIR}/games/directional.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/drivers/oled.o ${OBJECTDIR}/drivers/joystick.o ${OBJECTDIR}/drivers/i2c.o ${OBJECTDIR}/games/stop_the_watch.o ${OBJECTDIR}/games/snake.o ${OBJECTDIR}/games/snake_app.o ${OBJECTDIR}/system/menu.o ${OBJECTDIR}/system/timer.o ${OBJECTDIR}/system/graphics.o ${OBJECTDIR}/system/neuroplay.o ${OBJECTDIR}/main.o ${OBJECTDIR}/drivers/buttons.o ${OBJECTDIR}/drivers/leds.o ${OBJECTDIR}/system/hardware_test.o ${OBJECTDIR}/drivers/neopixel.o ${OBJECTDIR}/drivers/buzzer.o ${OBJECTDIR}/games/Memorygame.o ${OBJECTDIR}/games/reaction.o ${OBJECTDIR}/games/quickdraw.o ${OBJECTDIR}/games/directional.o

# Source Files
SOURCEFILES=drivers/oled.c drivers/joystick.c drivers/i2c.c games/stop_the_watch.c games/snake.c games/snake_app.c system/menu.c system/timer.c system/graphics.c system/neuroplay.c main.c drivers/buttons.c drivers/leds.c system/hardware_test.c drivers/neopixel.c drivers/buzzer.c games/Memorygame.c games/reaction.c games/quickdraw.c games/directional.c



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
	${MAKE}  -f nbproject/Makefile-default.mk ${DISTDIR}/NeuroPlayV2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=24FJ64GA002
MP_LINKER_FILE_OPTION=,--script=p24FJ64GA002.gld
# ------------------------------------------------------------------------------------
# Rules for buildStep: compile
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/drivers/oled.o: drivers/oled.c  .generated_files/flags/default/c46b26df40e1601235c17aa9b4d8da18861341f9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/oled.o.d 
	@${RM} ${OBJECTDIR}/drivers/oled.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/oled.c  -o ${OBJECTDIR}/drivers/oled.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/oled.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/joystick.o: drivers/joystick.c  .generated_files/flags/default/240ce4892a021753b6883341d2719702309679d0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/joystick.o.d 
	@${RM} ${OBJECTDIR}/drivers/joystick.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/joystick.c  -o ${OBJECTDIR}/drivers/joystick.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/joystick.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/i2c.o: drivers/i2c.c  .generated_files/flags/default/8c74f7cae7442d8440151e9f256b8e8395850a18 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/i2c.o.d 
	@${RM} ${OBJECTDIR}/drivers/i2c.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/i2c.c  -o ${OBJECTDIR}/drivers/i2c.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/i2c.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/stop_the_watch.o: games/stop_the_watch.c  .generated_files/flags/default/315d024da06784ed737fa5c0e41944a85e5e77aa .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/stop_the_watch.o.d 
	@${RM} ${OBJECTDIR}/games/stop_the_watch.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/stop_the_watch.c  -o ${OBJECTDIR}/games/stop_the_watch.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/stop_the_watch.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/snake.o: games/snake.c  .generated_files/flags/default/cdf6b1ed935d92bbce5a354f5a1405e105b74788 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/snake.o.d 
	@${RM} ${OBJECTDIR}/games/snake.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/snake.c  -o ${OBJECTDIR}/games/snake.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/snake.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/snake_app.o: games/snake_app.c  .generated_files/flags/default/3faf6e987dac6c7c003ae2399be1d6f88e09206f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/snake_app.o.d 
	@${RM} ${OBJECTDIR}/games/snake_app.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/snake_app.c  -o ${OBJECTDIR}/games/snake_app.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/snake_app.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/system/menu.o: system/menu.c  .generated_files/flags/default/6951402d7269549336a169f3a723a38c1a05b2c2 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/system" 
	@${RM} ${OBJECTDIR}/system/menu.o.d 
	@${RM} ${OBJECTDIR}/system/menu.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  system/menu.c  -o ${OBJECTDIR}/system/menu.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/system/menu.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/system/timer.o: system/timer.c  .generated_files/flags/default/df11be12b52a5ac98fa6f685c62f989143df57fc .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/system" 
	@${RM} ${OBJECTDIR}/system/timer.o.d 
	@${RM} ${OBJECTDIR}/system/timer.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  system/timer.c  -o ${OBJECTDIR}/system/timer.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/system/timer.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/system/graphics.o: system/graphics.c  .generated_files/flags/default/f48d1e566eda3d8601af43d3c750fed3ef79e6e6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/system" 
	@${RM} ${OBJECTDIR}/system/graphics.o.d 
	@${RM} ${OBJECTDIR}/system/graphics.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  system/graphics.c  -o ${OBJECTDIR}/system/graphics.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/system/graphics.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/system/neuroplay.o: system/neuroplay.c  .generated_files/flags/default/d8483b3d7c23107cd608edaf0231774252993e0c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/system" 
	@${RM} ${OBJECTDIR}/system/neuroplay.o.d 
	@${RM} ${OBJECTDIR}/system/neuroplay.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  system/neuroplay.c  -o ${OBJECTDIR}/system/neuroplay.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/system/neuroplay.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/main.o: main.c  .generated_files/flags/default/483f2f62dcdfd245f479b3f74bd8a2caebf2e1e6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/main.o.d 
	@${RM} ${OBJECTDIR}/main.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  main.c  -o ${OBJECTDIR}/main.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/main.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/buttons.o: drivers/buttons.c  .generated_files/flags/default/e168fb52d5d8c523050feb42dfdafd69d937e92e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/buttons.o.d 
	@${RM} ${OBJECTDIR}/drivers/buttons.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/buttons.c  -o ${OBJECTDIR}/drivers/buttons.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/buttons.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/leds.o: drivers/leds.c  .generated_files/flags/default/b5f9b92e277fac5def086d1b670acc6a1ea939cb .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/leds.o.d 
	@${RM} ${OBJECTDIR}/drivers/leds.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/leds.c  -o ${OBJECTDIR}/drivers/leds.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/leds.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/system/hardware_test.o: system/hardware_test.c  .generated_files/flags/default/21de13f29a4348f3e00e25b833be5449406b78e0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/system" 
	@${RM} ${OBJECTDIR}/system/hardware_test.o.d 
	@${RM} ${OBJECTDIR}/system/hardware_test.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  system/hardware_test.c  -o ${OBJECTDIR}/system/hardware_test.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/system/hardware_test.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/neopixel.o: drivers/neopixel.c  .generated_files/flags/default/aacabaadcd764f7a0eff82dd780d83e8e89891a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/neopixel.o.d 
	@${RM} ${OBJECTDIR}/drivers/neopixel.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/neopixel.c  -o ${OBJECTDIR}/drivers/neopixel.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/neopixel.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/buzzer.o: drivers/buzzer.c  .generated_files/flags/default/1bacdd5f1c6beb46d2fd65ee92c43f628f1c2928 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/buzzer.o.d 
	@${RM} ${OBJECTDIR}/drivers/buzzer.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/buzzer.c  -o ${OBJECTDIR}/drivers/buzzer.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/buzzer.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/Memorygame.o: games/Memorygame.c  .generated_files/flags/default/c620993da667dc45d7c52cdd754aaf292b952a07 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/Memorygame.o.d 
	@${RM} ${OBJECTDIR}/games/Memorygame.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/Memorygame.c  -o ${OBJECTDIR}/games/Memorygame.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/Memorygame.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/reaction.o: games/reaction.c  .generated_files/flags/default/bdfa07f02dd0d62b8f87a24b5dda6daa7a694841 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/reaction.o.d 
	@${RM} ${OBJECTDIR}/games/reaction.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/reaction.c  -o ${OBJECTDIR}/games/reaction.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/reaction.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/quickdraw.o: games/quickdraw.c  .generated_files/flags/default/7cdc2d2cde57b58ac597c5319f60164b916611c6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/quickdraw.o.d 
	@${RM} ${OBJECTDIR}/games/quickdraw.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/quickdraw.c  -o ${OBJECTDIR}/games/quickdraw.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/quickdraw.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/directional.o: games/directional.c  .generated_files/flags/default/4c3e51100788139ebba1f8646b586a95d59c407 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/directional.o.d 
	@${RM} ${OBJECTDIR}/games/directional.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/directional.c  -o ${OBJECTDIR}/games/directional.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/directional.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SNAP=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
else
${OBJECTDIR}/drivers/oled.o: drivers/oled.c  .generated_files/flags/default/393bd4dc23c4b82fc1ba341b1630b35481ad950d .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/oled.o.d 
	@${RM} ${OBJECTDIR}/drivers/oled.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/oled.c  -o ${OBJECTDIR}/drivers/oled.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/oled.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/joystick.o: drivers/joystick.c  .generated_files/flags/default/f56c2c6f2f4a85645997d29548741a63199dc986 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/joystick.o.d 
	@${RM} ${OBJECTDIR}/drivers/joystick.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/joystick.c  -o ${OBJECTDIR}/drivers/joystick.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/joystick.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/i2c.o: drivers/i2c.c  .generated_files/flags/default/13a9c8bb17cfba472ce0cde64c5d722882d16698 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/i2c.o.d 
	@${RM} ${OBJECTDIR}/drivers/i2c.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/i2c.c  -o ${OBJECTDIR}/drivers/i2c.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/i2c.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/stop_the_watch.o: games/stop_the_watch.c  .generated_files/flags/default/3859fedb66b4398ecd5698544f0bcbe53469a850 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/stop_the_watch.o.d 
	@${RM} ${OBJECTDIR}/games/stop_the_watch.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/stop_the_watch.c  -o ${OBJECTDIR}/games/stop_the_watch.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/stop_the_watch.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/snake.o: games/snake.c  .generated_files/flags/default/6e921a39da04f985a932a31acaa289673f864793 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/snake.o.d 
	@${RM} ${OBJECTDIR}/games/snake.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/snake.c  -o ${OBJECTDIR}/games/snake.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/snake.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/snake_app.o: games/snake_app.c  .generated_files/flags/default/cc454b3bb046f9282ef4fd10cb4c363e7ee1d0c9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/snake_app.o.d 
	@${RM} ${OBJECTDIR}/games/snake_app.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/snake_app.c  -o ${OBJECTDIR}/games/snake_app.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/snake_app.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/system/menu.o: system/menu.c  .generated_files/flags/default/89b27f9beb9d3b86edcf5c3f296e51dfc79d2ec9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/system" 
	@${RM} ${OBJECTDIR}/system/menu.o.d 
	@${RM} ${OBJECTDIR}/system/menu.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  system/menu.c  -o ${OBJECTDIR}/system/menu.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/system/menu.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/system/timer.o: system/timer.c  .generated_files/flags/default/3288d738f24dedbddee5817a75ead980765e5794 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/system" 
	@${RM} ${OBJECTDIR}/system/timer.o.d 
	@${RM} ${OBJECTDIR}/system/timer.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  system/timer.c  -o ${OBJECTDIR}/system/timer.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/system/timer.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/system/graphics.o: system/graphics.c  .generated_files/flags/default/69d8d457c429ba03701a47a707a116403083190e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/system" 
	@${RM} ${OBJECTDIR}/system/graphics.o.d 
	@${RM} ${OBJECTDIR}/system/graphics.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  system/graphics.c  -o ${OBJECTDIR}/system/graphics.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/system/graphics.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/system/neuroplay.o: system/neuroplay.c  .generated_files/flags/default/5e2d087af2b24fe91d404a9d0ce35479302fcb88 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/system" 
	@${RM} ${OBJECTDIR}/system/neuroplay.o.d 
	@${RM} ${OBJECTDIR}/system/neuroplay.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  system/neuroplay.c  -o ${OBJECTDIR}/system/neuroplay.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/system/neuroplay.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/main.o: main.c  .generated_files/flags/default/234be6700eb3cc6af206d9a559faf9272f93edd .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/main.o.d 
	@${RM} ${OBJECTDIR}/main.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  main.c  -o ${OBJECTDIR}/main.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/main.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/buttons.o: drivers/buttons.c  .generated_files/flags/default/7dd2589f9c976918aff6c8c0111d1c82b827900e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/buttons.o.d 
	@${RM} ${OBJECTDIR}/drivers/buttons.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/buttons.c  -o ${OBJECTDIR}/drivers/buttons.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/buttons.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/leds.o: drivers/leds.c  .generated_files/flags/default/4d3ff0332736be1c3f5117db8dacee2d52b9c124 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/leds.o.d 
	@${RM} ${OBJECTDIR}/drivers/leds.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/leds.c  -o ${OBJECTDIR}/drivers/leds.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/leds.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/system/hardware_test.o: system/hardware_test.c  .generated_files/flags/default/2b8b9e14f22715632691b88a2b96e27e0ec2f4ed .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/system" 
	@${RM} ${OBJECTDIR}/system/hardware_test.o.d 
	@${RM} ${OBJECTDIR}/system/hardware_test.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  system/hardware_test.c  -o ${OBJECTDIR}/system/hardware_test.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/system/hardware_test.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/neopixel.o: drivers/neopixel.c  .generated_files/flags/default/51c4bd691da9b0dd9c03642c14344337b4b6ac26 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/neopixel.o.d 
	@${RM} ${OBJECTDIR}/drivers/neopixel.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/neopixel.c  -o ${OBJECTDIR}/drivers/neopixel.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/neopixel.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/drivers/buzzer.o: drivers/buzzer.c  .generated_files/flags/default/5f356acd27c3bd671ddb603840f1f9af1f5b21de .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/drivers" 
	@${RM} ${OBJECTDIR}/drivers/buzzer.o.d 
	@${RM} ${OBJECTDIR}/drivers/buzzer.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  drivers/buzzer.c  -o ${OBJECTDIR}/drivers/buzzer.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/drivers/buzzer.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/Memorygame.o: games/Memorygame.c  .generated_files/flags/default/c2cbcc3a13316830acd7d46ef0b486f3b50e336c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/Memorygame.o.d 
	@${RM} ${OBJECTDIR}/games/Memorygame.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/Memorygame.c  -o ${OBJECTDIR}/games/Memorygame.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/Memorygame.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/reaction.o: games/reaction.c  .generated_files/flags/default/4fa1cc2487ef5b3bc0c9134ec5441fbb38df79e9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/reaction.o.d 
	@${RM} ${OBJECTDIR}/games/reaction.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/reaction.c  -o ${OBJECTDIR}/games/reaction.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/reaction.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/quickdraw.o: games/quickdraw.c  .generated_files/flags/default/a476ede4a4c42955639e68f614244490299b41ad .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/quickdraw.o.d 
	@${RM} ${OBJECTDIR}/games/quickdraw.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/quickdraw.c  -o ${OBJECTDIR}/games/quickdraw.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/quickdraw.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/games/directional.o: games/directional.c  .generated_files/flags/default/50f9147e7515b7baf8a30177873a4d76394a2137 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/games" 
	@${RM} ${OBJECTDIR}/games/directional.o.d 
	@${RM} ${OBJECTDIR}/games/directional.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  games/directional.c  -o ${OBJECTDIR}/games/directional.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/games/directional.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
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
${DISTDIR}/NeuroPlayV2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk    
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -o ${DISTDIR}/NeuroPlayV2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}  ${OBJECTFILES_QUOTED_IF_SPACED}      -mcpu=$(MP_PROCESSOR_OPTION)        -D__DEBUG=__DEBUG -D__MPLAB_DEBUGGER_SNAP=1  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)   -mreserve=data@0x800:0x81F -mreserve=data@0x820:0x821 -mreserve=data@0x822:0x823 -mreserve=data@0x824:0x825 -mreserve=data@0x826:0x84F   -Wl,,,--defsym=__MPLAB_BUILD=1,--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,-D__DEBUG=__DEBUG,--defsym=__MPLAB_DEBUGGER_SNAP=1,$(MP_LINKER_FILE_OPTION),--stack=16,--check-sections,--data-init,--pack-data,--handles,--isr,--no-gc-sections,--fill-upper=0,--stackguard=16,--no-force-link,--smart-io,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--report-mem,--memorysummary,${DISTDIR}/memoryfile.xml$(MP_EXTRA_LD_POST)  -mdfp="${DFP_DIR}/xc16" 
	
else
${DISTDIR}/NeuroPlayV2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk   
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -o ${DISTDIR}/NeuroPlayV2.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX}  ${OBJECTFILES_QUOTED_IF_SPACED}      -mcpu=$(MP_PROCESSOR_OPTION)        -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -Wl,,,--defsym=__MPLAB_BUILD=1,$(MP_LINKER_FILE_OPTION),--stack=16,--check-sections,--data-init,--pack-data,--handles,--isr,--no-gc-sections,--fill-upper=0,--stackguard=16,--no-force-link,--smart-io,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--report-mem,--memorysummary,${DISTDIR}/memoryfile.xml$(MP_EXTRA_LD_POST)  -mdfp="${DFP_DIR}/xc16" 
	${MP_CC_DIR}\\xc16-bin2hex ${DISTDIR}/NeuroPlayV2.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} -a  -omf=elf   -mdfp="${DFP_DIR}/xc16" 
	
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
