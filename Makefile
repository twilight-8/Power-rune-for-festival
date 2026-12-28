CROSS ?= arm-none-eabi-
CC = $(CROSS)gcc
OBJCOPY = $(CROSS)objcopy
SIZE = $(CROSS)size
TARGET = build/Buff_Arm_V1
OBJDIR = $(TARGET)_obj
LDSCRIPT = stm32f405rg.ld
CSRC = $(wildcard Core/Src/*.c application/*.c bsp/*.c Drivers/STM32F4xx_HAL_Driver/Src/*.c)
ASM = Drivers/CMSIS/Device/ST/STM32F4xx/Source/Templates/gcc/startup_stm32f405xx.s
OBJ = $(patsubst %.c,$(OBJDIR)/%.o,$(CSRC)) $(OBJDIR)/startup.o
ARCH = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
INCS = -ICore/Inc -IDrivers/STM32F4xx_HAL_Driver/Inc -IDrivers/STM32F4xx_HAL_Driver/Inc/Legacy \
       -IDrivers/CMSIS/Device/ST/STM32F4xx/Include -IDrivers/CMSIS/Include -Ibsp -Iapplication -Iconfig
CFLAGS = $(ARCH) -std=c99 -Os -g -Wall -Wextra -ffunction-sections -fdata-sections -MMD -MP \
         $(INCS) -DSTM32F405xx -DUSE_HAL_DRIVER
# Use the CMSIS reset handler as the only startup. No hosted crt0 or stdio.
CRTI = $(shell $(CC) $(ARCH) -print-file-name=crti.o)
CRTN = $(shell $(CC) $(ARCH) -print-file-name=crtn.o)
LDFLAGS = $(ARCH) -nostartfiles --specs=nano.specs -Wl,--gc-sections,-Map=$(TARGET).map -T$(LDSCRIPT)
.PHONY: all clean test show verify
all: $(TARGET).hex
$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@
	$(SIZE) $<
$(TARGET).elf: $(OBJ) $(LDSCRIPT)
	$(CC) $(CRTI) $(OBJ) $(CRTN) $(LDFLAGS) -o $@
$(OBJDIR)/Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_flash_ex.o: CFLAGS += -Wno-unused-parameter
$(OBJDIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@
$(OBJDIR)/startup.o: $(ASM)
	@mkdir -p $(@D)
	$(CC) $(ARCH) -x assembler-with-cpp -c $< -o $@
test:
	python3 tests/check.py
clean:
	rm -rf build
-include $(OBJ:.o=.d)

verify: all
	python3 tests/verify_hex.py $(TARGET)
# Separate objects per panel to avoid accidentally reusing another setting.
show:
	@set -e; for pos in 1 2 3 4 5; do \
	  $(MAKE) --no-print-directory TARGET=build/Show_P$$pos CPPFLAGS="-DTRIAL_PHOTO_MS=0 -DTRIAL_POSITION=$$pos" verify; \
	done
