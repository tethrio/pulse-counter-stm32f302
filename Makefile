# Builds the pulse counter controller for the STM32F302CB with arm-none-eabi-gcc.
#   make          build build/pulse-counter.elf, .bin and .hex
#   make flash    program through an ST-LINK (needs st-flash)

BUILD := build
TARGET := $(BUILD)/pulse-counter

CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
SIZE := arm-none-eabi-size

CPU := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS := $(CPU) -std=gnu11 -Os -g -ffunction-sections -fdata-sections -fcommon -Wall \
          -DSTM32F302xC -DUSE_HAL_DRIVER \
          -IInc -IDrivers/STM32F3xx_HAL_Driver/Inc -IDrivers/CMSIS/Device/ST/STM32F3xx/Include \
          -IDrivers/CMSIS/Include
LDFLAGS := $(CPU) -T STM32F302CB_FLASH.ld --specs=nano.specs --specs=nosys.specs \
           -Wl,--gc-sections -Wl,-Map=$(TARGET).map

SRCS := $(wildcard Src/*.c) $(wildcard Drivers/STM32F3xx_HAL_Driver/Src/*.c)
OBJS := $(patsubst %.c,$(BUILD)/%.o,$(SRCS)) $(BUILD)/startup/startup_stm32f302xc.o

all: $(TARGET).bin $(TARGET).hex

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/startup/%.o: startup/%.s
	@mkdir -p $(dir $@)
	$(CC) $(CPU) -c $< -o $@

$(TARGET).elf: $(OBJS) STM32F302CB_FLASH.ld
	$(CC) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

flash: $(TARGET).bin
	st-flash --reset write $< 0x08000000

clean:
	rm -rf $(BUILD)

.PHONY: all flash clean
