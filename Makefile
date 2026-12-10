TARGET = hover
DEBUG = 1
OPT ?= -Og -fcommon -Wno-implicit-function-declaration -Wno-int-conversion
BUILD_DIR = build
BOARD ?= YST_DXT_J20_V51

C_SOURCES = \
app/main.c \
core/system.c \
core/interrupts.c \
drivers/motor/motor.c \
drivers/rc/rc_pwm.c \
drivers/ui/ui.c \
drivers/diag/diag.c \
services/drive/drive.c \
services/safety/safety.c \
vendor/Src/setup.c \
vendor/Src/uart.c \
vendor/Src/system_at32f4xx.c \
vendor/Src/BLDC_controller.c \
vendor/Src/BLDC_controller_data.c \
vendor/Drivers/HAL_Driver/src/at32f4xx_flash.c \
vendor/Drivers/HAL_Driver/src/at32f4xx_rcc.c \
vendor/Drivers/HAL_Driver/src/at32f4xx_tim.c \
vendor/Drivers/HAL_Driver/src/at32f4xx_gpio.c \
vendor/Drivers/HAL_Driver/src/at32f4xx_adc.c \
vendor/Drivers/HAL_Driver/src/at32f4xx_pwr.c \
vendor/Drivers/HAL_Driver/src/at32f4xx_usart.c \
vendor/Drivers/HAL_Driver/src/at32f4xx_i2c.c \
vendor/Drivers/HAL_Driver/src/at32f4xx_dma.c \
vendor/Drivers/HAL_Driver/src/at32f4xx_exti.c \
vendor/Drivers/HAL_Driver/src/misc.c

ASM_SOURCES = vendor/startup_at32f413rx_hd.s

PREFIX ?= arm-none-eabi-
CC = $(PREFIX)gcc
AS = $(PREFIX)gcc -x assembler-with-cpp
CP = $(PREFIX)objcopy
SZ = $(PREFIX)size
HEX = $(CP) -O ihex
BIN = $(CP) -O binary -S

CPU = -mcpu=cortex-m4
FPU = -mfpu=fpv4-sp-d16
FLOAT-ABI = -mfloat-abi=softfp
MCU = $(CPU) -mthumb $(FPU) $(FLOAT-ABI)

C_DEFS = -DUSE_HAL_DRIVER -DAT32F413Rx_HD -DBOARD_$(BOARD)

C_INCLUDES = \
-Iconfig \
-Iconfig/boards \
-Icore \
-Idrivers/motor \
-Idrivers/rc \
-Idrivers/ui \
-Idrivers/diag \
-Iservices/drive \
-Iservices/safety \
-Ivendor/Inc \
-Ivendor/Drivers/HAL_Driver/inc \
-Ivendor/Drivers/CMSIS/CM4/DeviceSupport \
-Ivendor/Drivers/CMSIS/CM4/CoreSupport

ASFLAGS = $(MCU) $(C_INCLUDES) $(OPT) -Wall -fdata-sections -ffunction-sections
CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT) -Wall -fdata-sections -ffunction-sections -std=gnu11
ifeq ($(DEBUG), 1)
CFLAGS += -g -gdwarf-2
endif
CFLAGS += -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.d)"

LDSCRIPT = vendor/AT32F413xC_FLASH.ld
LIBS = -lc -lm -lnosys
LDFLAGS = $(MCU) -specs=nano.specs -T$(LDSCRIPT) $(LIBS) -Wl,-Map=$(BUILD_DIR)/$(TARGET).map,--cref -Wl,--gc-sections

all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
vpath %.c $(sort $(dir $(C_SOURCES)))
OBJECTS += $(addprefix $(BUILD_DIR)/,$(notdir $(ASM_SOURCES:.s=.o)))
vpath %.s $(sort $(dir $(ASM_SOURCES)))

$(BUILD_DIR)/%.o: %.c Makefile | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Wa,-a,-ad,-alms=$(BUILD_DIR)/$(notdir $(<:.c=.lst)) $< -o $@ -include vendor/Inc/at32f4xx_conf.h

$(BUILD_DIR)/%.o: %.s Makefile | $(BUILD_DIR)
	$(AS) -c $(ASFLAGS) $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS) Makefile
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SZ) $@

$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(HEX) $< $@

$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(BIN) $< $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	-rm -fR .dep $(BUILD_DIR)/*

flash:
	./tools/flash.sh

flash-jlink:
	JLinkExe -if swd -device Cortex-M4 -speed 4000 -SettingsFile ./tools/jlink/JLinkSettings.ini -CommanderScript ./tools/jlink/jlink-command.jlink

unlock:
	./tools/flash.sh unlock

-include $(shell mkdir .dep 2>/dev/null) $(wildcard .dep/*)
