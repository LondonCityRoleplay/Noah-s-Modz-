
ROOT := $(abspath ..)

OO_PS4_TOOLCHAIN ?=
GOLDHEN_SDK ?=

CC := $(OO_PS4_TOOLCHAIN)/bin/orbis-clang
LD := $(OO_PS4_TOOLCHAIN)/bin/orbis-ld
CREATE_FSELF := $(OO_PS4_TOOLCHAIN)/bin/linux/create-fself

BUILD_DIR := build
OUTPUT_DIR := bin
TARGET := $(OUTPUT_DIR)/NoahsModz.prx

COMMON_DIR := $(ROOT)/common
INCLUDE_DIR := $(ROOT)/include
SDK_INCLUDE_DIR := $(GOLDHEN_SDK)/include

CFLAGS := \
	--target=x86_64-pc-freebsd12-elf \
	-fPIC \
	-funwind-tables \
	-c \
	-isysroot $(OO_PS4_TOOLCHAIN) \
	-isystem $(OO_PS4_TOOLCHAIN)/include \
	-I$(COMMON_DIR) \
	-I$(INCLUDE_DIR) \
	-I$(SDK_INCLUDE_DIR)

LDFLAGS := \
	-m elf_x86_64 \
	-pie \
	--script $(OO_PS4_TOOLCHAIN)/link.x \
	-e _init \
	--eh-frame-hdr \
	-L$(OO_PS4_TOOLCHAIN)/lib \
	-L$(GOLDHEN_SDK) \
	-lSceLibcInternal \
	-lGoldHEN_Hook \
	-lkernel \
	-lSceSysmodule

SOURCES := \
	source/main.c \
	$(COMMON_DIR)/plugin_common.c

OBJECTS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(SOURCES))

.PHONY: all clean check

all: check $(TARGET)

check:
	@test -n "$(OO_PS4_TOOLCHAIN)" || (echo "OO_PS4_TOOLCHAIN is not set"; exit 1)
	@test -n "$(GOLDHEN_SDK)" || (echo "GOLDHEN_SDK is not set"; exit 1)
	@test -f "$(GOLDHEN_SDK)/build/crtprx.o" || (echo "GoldHEN crtprx.o not found"; exit 1)
	@test -f "$(GOLDHEN_SDK)/libGoldHEN_Hook.a" || (echo "GoldHEN hook library not found"; exit 1)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -o $@

$(TARGET): $(OBJECTS)
	@mkdir -p $(OUTPUT_DIR)
	$(LD) $(LDFLAGS) \
		$(GOLDHEN_SDK)/build/crtprx.o \
		$(OBJECTS) \
		-o $(BUILD_DIR)/NoahsModz.elf
	$(CREATE_FSELF) \
		--lib $(BUILD_DIR)/NoahsModz.elf \
		--paid 0x3800000000000011 \
		$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(OUTPUT_DIR)
