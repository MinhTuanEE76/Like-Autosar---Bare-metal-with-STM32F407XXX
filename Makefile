PROJ_NAME := stm32f407xxx_driver

PRO_DIR   := .
OUT_DIR   := $(PRO_DIR)/output
OBJ_DIR   := $(OUT_DIR)/obj

COMPILER_DIR := C:/GCC_Toolchain

CC      := $(COMPILER_DIR)/bin/arm-none-eabi-gcc
OBJCOPY := $(COMPILER_DIR)/bin/arm-none-eabi-objcopy
SIZE    := $(COMPILER_DIR)/bin/arm-none-eabi-size


CPU := cortex-m4

LINKER_FILE := $(PRO_DIR)/Target/STM32F407XXX/Linker/stm32f4xx_linker.ld

SRC_DIRS :=                        							\
$(PRO_DIR)/					      							\
$(PRO_DIR)/Integration/		      							\
$(PRO_DIR)/Target/STM32F407XXX/Startup						\
$(PRO_DIR)/Mcal/Mcu											\
$(PRO_DIR)/Mcal/Port										\
$(PRO_DIR)/Bsw/Communication/CanIf							\
$(PRO_DIR)/Mcal/Dio											\
$(PRO_DIR)/Mcal/Can											\
$(PRO_DIR)/Mcal/Gpt											\
$(PRO_DIR)/Target/STM32F407XXX/NVIC							\
$(PRO_DIR)/Target/STM32F407XXX/VectorTable					\
$(PRO_DIR)/third_party/FreeRTOS_Kernel/portable/GCC/ARM_CM4F \
$(PRO_DIR)/third_party/FreeRTOS_Kernel/portable/MemMang		 \
$(PRO_DIR)/third_party/FreeRTOS_Kernel						 \
$(PRO_DIR)/config											\
$(PRO_DIR)/Mcal/Uart										\ 


INC_DIRS := 												\
$(PRO_DIR)/Integration/		      							\
$(PRO_DIR)/Mcal/Mcu											\
$(PRO_DIR)/Mcal/Port										\
$(PRO_DIR)/Mcal/Dio											\
$(PRO_DIR)/Mcal/Can                                         \
$(PRO_DIR)/Mcal/Gpt											\
$(PRO_DIR)/Target/STM32F407XXX/Registers 					\
$(PRO_DIR)/Target/STM32F407XXX/Registers/Core				\
$(PRO_DIR)/Target/STM32F407XXX/Registers/Peripherals		\
$(PRO_DIR)/Bsw/Communication/Com_Stack						\
$(PRO_DIR)/Bsw/Communication/CanIf							\
$(PRO_DIR)/Target/STM32F407XXX/NVIC							\
$(PRO_DIR)/Target/STM32F407XXX/VectorTable					\
$(PRO_DIR)/third_party/FreeRTOS_Kernel/include				\
$(PRO_DIR)/third_party/FreeRTOS_Kernel/portable/GCC/ARM_CM4F \
$(PRO_DIR)/third_party/FreeRTOS_Kernel/portable/MemMang		 \
$(PRO_DIR)/config											\
$(PRO_DIR)/Mcal/Uart										\


SRC_FILES := $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))


OBJ_FILES := $(patsubst $(PRO_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC_FILES))

DEP_FILES := $(OBJ_FILES:.o=.d)

INCLUDE_FLAGS := $(foreach dir,$(INC_DIRS),-I$(dir))

CFLAGS := \
-mcpu=$(CPU) \
-mthumb \
-mfpu=fpv4-sp-d16 \
-mfloat-abi=hard  \
-std=gnu11 \
-O0 \
-g3 \
-Wall \
-Wextra \
-ffunction-sections \
-fdata-sections \
-MMD \
-MP \
$(INCLUDE_FLAGS)

LDFLAGS := \
-T $(LINKER_FILE) \
-mcpu=$(CPU) \
-mfpu=fpv4-sp-d16 \
-mfloat-abi=hard  \
-mthumb \
-Wl,-Map=$(OUT_DIR)/$(PROJ_NAME).map \
-Wl,--gc-sections \
--specs=nano.specs \
--specs=nosys.specs

all: build

build: $(OUT_DIR)/$(PROJ_NAME).elf

# 

$(OUT_DIR)/$(PROJ_NAME).elf: $(OBJ_FILES)
	mkdir -p $(OUT_DIR)
	$(CC) $(OBJ_FILES) $(LDFLAGS) -o $@
	$(OBJCOPY) -O binary $@ $(OUT_DIR)/$(PROJ_NAME).bin
	$(OBJCOPY) -O ihex   $@ $(OUT_DIR)/$(PROJ_NAME).hex

	$(SIZE) $@

	@echo ""
	@echo "========== BUILD SUCCESS =========="

$(OBJ_DIR)/%.o: $(PRO_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OUT_DIR)

run:
	$(PRO_DIR)/ST_LINK/ST-LINK_CLI -p "$(OUT_DIR)/$(PROJ_NAME).hex" 0x08000000
	$(PRO_DIR)/ST_LINK/ST-LINK_CLI -rst


print-%:
	@echo '$*=$($*)'

-include $(DEP_FILES)